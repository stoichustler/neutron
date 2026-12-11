// Copyright 2026 The Fuchsia Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef SRC_DEVICES_BLOCK_DRIVERS_RK_SDHCI_RK_SDHCI_H_
#define SRC_DEVICES_BLOCK_DRIVERS_RK_SDHCI_RK_SDHCI_H_

#include <fuchsia/hardware/clock/cpp/banjo.h>
#include <fuchsia/hardware/sdhci/cpp/banjo.h>
#include <lib/mmio/mmio.h>

#include <ddktl/device.h>

namespace sdhci {

class RkSdhci;
using DeviceType = ddk::Device<RkSdhci>;

class RkSdhci : public DeviceType, public ddk::SdhciProtocol<RkSdhci, ddk::base_protocol> {
 public:
  static zx_status_t Create(void* ctx, zx_device_t* parent);

  virtual ~RkSdhci() = default;

  void DdkRelease() { delete this; }

  zx_status_t SdhciGetInterrupt(zx::interrupt* out_irq);
  zx_status_t SdhciGetMmio(zx::vmo* out_mmio, zx_off_t* out_offset);
  zx_status_t SdhciGetBti(uint32_t index, zx::bti* out_bti);
  uint32_t SdhciGetBaseClock();
  uint64_t SdhciGetQuirks(uint64_t* out_dma_boundary_alignment);
  void SdhciHwReset();

 private:
  RkSdhci(zx_device_t* parent, ddk::MmioBuffer core_mmio, zx::interrupt irq, zx::bti bti,
          ddk::ClockProtocolClient core_clk, ddk::ClockProtocolClient bus_clk,
          ddk::ClockProtocolClient axi_clk, ddk::ClockProtocolClient block_clk,
          ddk::ClockProtocolClient timer_clk)
      : DeviceType(parent),
        core_mmio_(std::move(core_mmio)),
        irq_(std::move(irq)),
        bti_(std::move(bti)),
        core_clk_(core_clk),
        bus_clk_(bus_clk),
        axi_clk_(axi_clk),
        block_clk_(block_clk),
        timer_clk_(timer_clk) {}

  zx_status_t EnableClocks();
  void DllBypass();

  ddk::MmioBuffer core_mmio_;
  zx::interrupt irq_;
  zx::bti bti_;
  ddk::ClockProtocolClient core_clk_;
  ddk::ClockProtocolClient bus_clk_;
  ddk::ClockProtocolClient axi_clk_;
  ddk::ClockProtocolClient block_clk_;
  ddk::ClockProtocolClient timer_clk_;
};

}  // namespace sdhci

#endif  // SRC_DEVICES_BLOCK_DRIVERS_RK_SDHCI_RK_SDHCI_H_
