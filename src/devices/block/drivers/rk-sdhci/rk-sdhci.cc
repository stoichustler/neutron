// Copyright 2026 The Fuchsia Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "rk-sdhci.h"

#include <lib/ddk/debug.h>
#include <lib/ddk/driver.h>
#include <lib/device-protocol/pdev.h>

#include <cstdint>
#include <memory>
#include <optional>

#include <fbl/alloc_checker.h>

#include "src/devices/block/drivers/rk-sdhci/rk-sdhci-bind.h"

namespace {

// U-Boot rockchip_sdhci.c rk3568_data, clock < 100 MHz. Absolute offsets.
constexpr uint32_t kHostCtrl3 = 0x508;
constexpr uint32_t kEmmcControl = 0x52c;
constexpr uint32_t kCardIsEmmc = 1u << 0;
constexpr uint32_t kCmdConflictCheck = 1u << 0;

constexpr uint32_t kDllCtrl = 0x800;
constexpr uint32_t kDllRxclk = 0x804;
constexpr uint32_t kDllTxclk = 0x808;
constexpr uint32_t kDllStrbin = 0x80c;
constexpr uint32_t kDllCmdout = 0x810;
constexpr uint32_t kDllStart = 1u << 0;
constexpr uint32_t kDllBypass = 1u << 24;
constexpr uint32_t kDllDlyena = 1u << 27;
constexpr uint32_t kDllRxclkOriGate = 1u << 31;
constexpr uint32_t kStrbinDelayNumSel = 1u << 26;
constexpr uint32_t kStrbinDelayNumOffset = 16;
constexpr uint32_t kRk3568Ddr50StrbinDelay = 16;

constexpr uint32_t kHostControl1 = 0x28;
constexpr uint8_t kDataWidth4 = 1u << 1;
constexpr uint8_t kDataWidth8 = 1u << 5;
constexpr uint32_t kPowerControl = 0x29;
constexpr uint8_t kPowerOn = 1u << 0;
constexpr uint8_t kPower18v = 0b101 << 1;
constexpr uint32_t kHostControl2 = 0x3e;
constexpr uint16_t kUhsMask = 0x7;
constexpr uint16_t kSignalling18v = 1u << 3;

// Linux/U-Boot identify: clk_osc0_div_375k. Do not remux for HS; that CRC-fails
// GPT PIO. Card clock stays 375 kHz (slow, but the last working path).
// [20261211] Do not SetRate(gpll_200m) or drop NO_DMA. Divider-from-200 MHz
// plus ADMA2 is not a working HS path on this dwcmshc.
constexpr uint64_t kIdentifyHz = 375'000;
constexpr uint64_t kBclkHz = 200'000'000;

constexpr uint64_t kDmaBoundaryAlignment128M = 0x0800'0000;

}  // namespace

namespace sdhci {

zx_status_t RkSdhci::Create(void* ctx, zx_device_t* parent) {
  ddk::PDev pdev = ddk::PDev::FromFragment(parent);
  if (!pdev.is_valid()) {
    zxlogf(ERROR, "ZX_PROTOCOL_PDEV not available");
    return ZX_ERR_NO_RESOURCES;
  }

  ddk::ClockProtocolClient core_clk(parent, "core");
  ddk::ClockProtocolClient bus_clk(parent, "bus");
  ddk::ClockProtocolClient axi_clk(parent, "axi");
  ddk::ClockProtocolClient block_clk(parent, "block");
  ddk::ClockProtocolClient timer_clk(parent, "timer");
  if (!core_clk.is_valid() || !bus_clk.is_valid() || !axi_clk.is_valid() || !block_clk.is_valid() ||
      !timer_clk.is_valid()) {
    zxlogf(ERROR, "clock fragments not available");
    return ZX_ERR_NO_RESOURCES;
  }

  std::optional<ddk::MmioBuffer> core_mmio;
  zx_status_t status = pdev.MapMmio(0, &core_mmio);
  if (status != ZX_OK) {
    zxlogf(ERROR, "MapMmio failed: %d", status);
    return status;
  }

  zx::interrupt irq;
  if ((status = pdev.GetInterrupt(0, &irq)) != ZX_OK) {
    zxlogf(ERROR, "GetInterrupt failed: %d", status);
    return status;
  }

  zx::bti bti;
  if ((status = pdev.GetBti(0, &bti)) != ZX_OK) {
    zxlogf(ERROR, "GetBti failed: %d", status);
    return status;
  }

  fbl::AllocChecker ac;
  auto device = std::unique_ptr<RkSdhci>(new (&ac) RkSdhci(
      parent, *std::move(core_mmio), std::move(irq), std::move(bti), core_clk, bus_clk, axi_clk,
      block_clk, timer_clk));
  if (!ac.check()) {
    return ZX_ERR_NO_MEMORY;
  }

  if ((status = device->EnableClocks()) != ZX_OK) {
    return status;
  }

  if ((status = device->DdkAdd("rk-sdhci")) != ZX_OK) {
    zxlogf(ERROR, "DdkAdd failed: %d", status);
    return status;
  }

  __UNUSED auto* dummy = device.release();
  return ZX_OK;
}

zx_status_t RkSdhci::EnableClocks() {
  zx_status_t status;
  if ((status = core_clk_.Enable()) != ZX_OK || (status = bus_clk_.Enable()) != ZX_OK ||
      (status = axi_clk_.Enable()) != ZX_OK || (status = block_clk_.Enable()) != ZX_OK ||
      (status = timer_clk_.Enable()) != ZX_OK) {
    zxlogf(ERROR, "clock enable failed: %d", status);
    return status;
  }
  if ((status = core_clk_.SetRate(kIdentifyHz)) != ZX_OK) {
    zxlogf(ERROR, "CCLK_EMMC SetRate(%lu) failed: %d", kIdentifyHz, status);
    return status;
  }
  if ((status = block_clk_.SetRate(kBclkHz)) != ZX_OK) {
    zxlogf(ERROR, "BCLK_EMMC SetRate(%lu) failed: %d", kBclkHz, status);
    return status;
  }
  return ZX_OK;
}

zx_status_t RkSdhci::SdhciGetInterrupt(zx::interrupt* out_irq) {
  out_irq->reset(irq_.release());
  return ZX_OK;
}

zx_status_t RkSdhci::SdhciGetMmio(zx::vmo* out_mmio, zx_off_t* out_offset) {
  core_mmio_.get_vmo()->duplicate(ZX_RIGHT_SAME_RIGHTS, out_mmio);
  *out_offset = core_mmio_.get_offset();
  return ZX_OK;
}

zx_status_t RkSdhci::SdhciGetBti(uint32_t index, zx::bti* out_bti) {
  *out_bti = std::move(bti_);
  return ZX_OK;
}

uint32_t RkSdhci::SdhciGetBaseClock() {
  uint64_t hz = 0;
  if (core_clk_.GetRate(&hz) == ZX_OK && hz != 0 && hz <= UINT32_MAX) {
    return static_cast<uint32_t>(hz);
  }
  return static_cast<uint32_t>(kIdentifyHz);
}

uint64_t RkSdhci::SdhciGetQuirks(uint64_t* out_dma_boundary_alignment) {
  *out_dma_boundary_alignment = kDmaBoundaryAlignment128M;
  return SDHCI_QUIRK_STRIP_RESPONSE_CRC_PRESERVE_ORDER | SDHCI_QUIRK_NO_DMA |
         SDHCI_QUIRK_NON_STANDARD_TUNING | SDHCI_QUIRK_NO_DDR |
         SDHCI_QUIRK_USE_DMA_BOUNDARY_ALIGNMENT;
}

void RkSdhci::DllBypass() {
  core_mmio_.Write32(0, kDllCtrl);
  uint32_t ctrl3 = core_mmio_.Read32(kHostCtrl3);
  ctrl3 &= ~kCmdConflictCheck;
  core_mmio_.Write32(ctrl3, kHostCtrl3);
  core_mmio_.Write32(kDllBypass | kDllStart, kDllCtrl);
  core_mmio_.Write32(kDllRxclkOriGate, kDllRxclk);
  core_mmio_.Write32(0, kDllTxclk);
  core_mmio_.Write32(0, kDllCmdout);
  core_mmio_.Write32(
      kDllDlyena | kStrbinDelayNumSel | (kRk3568Ddr50StrbinDelay << kStrbinDelayNumOffset),
      kDllStrbin);
}

void RkSdhci::SdhciHwReset() {
  (void)EnableClocks();

  // GO_IDLE is 1-bit. SPL left 8-bit; 8-bit host + 1-bit card CRC-fails EXT_CSD.
  uint8_t ctrl1 = core_mmio_.Read8(kHostControl1);
  ctrl1 &= static_cast<uint8_t>(~(kDataWidth4 | kDataWidth8));
  core_mmio_.Write8(ctrl1, kHostControl1);

  core_mmio_.Write8(kPower18v | kPowerOn, kPowerControl);
  uint16_t ctrl2 = core_mmio_.Read16(kHostControl2);
  ctrl2 = static_cast<uint16_t>((ctrl2 & ~kUhsMask) | kSignalling18v);
  core_mmio_.Write16(ctrl2, kHostControl2);

  uint32_t emmc = core_mmio_.Read32(kEmmcControl);
  emmc |= kCardIsEmmc;
  core_mmio_.Write32(emmc, kEmmcControl);

  DllBypass();
}

}  // namespace sdhci

static constexpr zx_driver_ops_t rk_sdhci_driver_ops = []() -> zx_driver_ops_t {
  zx_driver_ops_t ops = {};
  ops.version = DRIVER_OPS_VERSION;
  ops.bind = sdhci::RkSdhci::Create;
  return ops;
}();

ZIRCON_DRIVER(rk_sdhci, rk_sdhci_driver_ops, "zircon", "0.1");
