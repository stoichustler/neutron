// Copyright 2026 The Fuchsia Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "rk-clk.h"

#include <lib/ddk/debug.h>
#include <lib/ddk/driver.h>
#include <lib/device-protocol/pdev.h>

#include <cstdint>
#include <iterator>
#include <limits>
#include <memory>
#include <optional>

#include <fbl/alloc_checker.h>
#include <fbl/auto_lock.h>
#include <soc/rk3568/rk3568-clk.h>
#include <soc/rk3588/rk3588-clk.h>

#include "src/devices/clock/drivers/rk-clk/rk-clk-bind.h"

namespace clk {
namespace {

// clk-rk3568.c cclk_emmc_p / gpll200_gpll150_cpll125_p. Rates assume
// SPL left GPLL/CPLL at Linux assigned-clock-rates.
constexpr uint64_t kRk3568CclkParents[] = {
    24'000'000, 200'000'000, 150'000'000, 100'000'000, 50'000'000, 375'000,
};
constexpr uint64_t kRk3568BclkParents[] = {200'000'000, 150'000'000, 125'000'000};
constexpr uint64_t kXin24m[] = {24'000'000};

constexpr uint64_t kRk3588CclkParents[] = {1'188'000'000, 1'500'000'000, 24'000'000};
constexpr uint64_t kRk3588BclkParents[] = {1'188'000'000, 1'500'000'000};

constexpr RkClkDesc kRk3568Clocks[] = {
    {rk3568::kAclkEmmc, rk3568::ClkgateCon(9), 5, 0, 0, 0, nullptr, 0},
    {rk3568::kHclkEmmc, rk3568::ClkgateCon(9), 6, 0, 0, 0, nullptr, 0},
    {rk3568::kBclkEmmc, rk3568::ClkgateCon(9), 7, rk3568::ClkselCon(28), 8, 2, kRk3568BclkParents,
     std::size(kRk3568BclkParents)},
    {rk3568::kCclkEmmc, rk3568::ClkgateCon(9), 8, rk3568::ClkselCon(28), 12, 3, kRk3568CclkParents,
     std::size(kRk3568CclkParents)},
    {rk3568::kTclkEmmc, rk3568::ClkgateCon(9), 9, 0, 0, 0, kXin24m, 1},
};

constexpr RkClkDesc kRk3588Clocks[] = {
    {rk3588::kHclkEmmc, rk3588::ClkgateCon(31), 4, 0, 0, 0, nullptr, 0},
    {rk3588::kAclkEmmc, rk3588::ClkgateCon(31), 5, 0, 0, 0, nullptr, 0},
    {rk3588::kCclkEmmc, rk3588::ClkgateCon(31), 6, rk3588::ClkselCon(77), 14, 2, kRk3588CclkParents,
     std::size(kRk3588CclkParents)},
    {rk3588::kBclkEmmc, rk3588::ClkgateCon(31), 7, rk3588::ClkselCon(78), 5, 1, kRk3588BclkParents,
     std::size(kRk3588BclkParents)},
    {rk3588::kTmclkEmmc, rk3588::ClkgateCon(31), 8, 0, 0, 0, kXin24m, 1},
};

}  // namespace

zx_status_t RkClk::Create(void* ctx, zx_device_t* parent) {
  ddk::PDev pdev(parent);
  if (!pdev.is_valid()) {
    zxlogf(ERROR, "ZX_PROTOCOL_PDEV not available");
    return ZX_ERR_NO_RESOURCES;
  }

  std::optional<ddk::MmioBuffer> cru_mmio;
  zx_status_t status = pdev.MapMmio(0, &cru_mmio);
  if (status != ZX_OK) {
    zxlogf(ERROR, "MapMmio failed: %d", status);
    return status;
  }

  // RK3568 CRU is 4 KiB; RK3588 CRU window is larger (clk.h RK3588_*_CRU_BASE).
  const RkClkDesc* clocks = kRk3568Clocks;
  size_t clock_count = std::size(kRk3568Clocks);
  if (cru_mmio->get_size() > rk3568::kCruSize) {
    clocks = kRk3588Clocks;
    clock_count = std::size(kRk3588Clocks);
  }

  fbl::AllocChecker ac;
  auto device =
      std::unique_ptr<RkClk>(new (&ac) RkClk(parent, *std::move(cru_mmio), clocks, clock_count));
  if (!ac.check()) {
    return ZX_ERR_NO_MEMORY;
  }

  if ((status = device->DdkAdd("rk-clk")) != ZX_OK) {
    zxlogf(ERROR, "DdkAdd failed: %d", status);
    return status;
  }

  __UNUSED auto* dummy = device.release();
  return ZX_OK;
}

const RkClkDesc* RkClk::Find(uint32_t id) const {
  for (size_t i = 0; i < clock_count_; i++) {
    if (clocks_[i].id == id) {
      return &clocks_[i];
    }
  }
  return nullptr;
}

uint32_t RkClk::HiwordWrite(uint32_t mask, uint32_t value) const {
  return (mask << 16) | (value & mask);
}

zx_status_t RkClk::ClockImplEnable(uint32_t id) {
  const RkClkDesc* clk = Find(id);
  if (clk == nullptr) {
    return ZX_ERR_NOT_SUPPORTED;
  }
  fbl::AutoLock lock(&lock_);
  // GFLAGS SET_TO_DISABLE: write 0 to ungate.
  cru_mmio_.Write32(HiwordWrite(1u << clk->gate_bit, 0), clk->gate_reg);
  return ZX_OK;
}

zx_status_t RkClk::ClockImplDisable(uint32_t id) {
  const RkClkDesc* clk = Find(id);
  if (clk == nullptr) {
    return ZX_ERR_NOT_SUPPORTED;
  }
  fbl::AutoLock lock(&lock_);
  cru_mmio_.Write32(HiwordWrite(1u << clk->gate_bit, 1u << clk->gate_bit), clk->gate_reg);
  return ZX_OK;
}

zx_status_t RkClk::ClockImplIsEnabled(uint32_t id, bool* out_enabled) {
  const RkClkDesc* clk = Find(id);
  if (clk == nullptr) {
    return ZX_ERR_NOT_SUPPORTED;
  }
  fbl::AutoLock lock(&lock_);
  const uint32_t gated = cru_mmio_.Read32(clk->gate_reg) & (1u << clk->gate_bit);
  *out_enabled = gated == 0;
  return ZX_OK;
}

zx_status_t RkClk::ClockImplQuerySupportedRate(uint32_t id, uint64_t max_rate,
                                               uint64_t* out_best_rate) {
  const RkClkDesc* clk = Find(id);
  if (clk == nullptr || clk->parent_count == 0) {
    return ZX_ERR_NOT_SUPPORTED;
  }
  uint64_t best = 0;
  for (uint32_t i = 0; i < clk->parent_count; i++) {
    if (clk->parents[i] <= max_rate && clk->parents[i] > best) {
      best = clk->parents[i];
    }
  }
  if (best == 0) {
    return ZX_ERR_NOT_FOUND;
  }
  *out_best_rate = best;
  return ZX_OK;
}

zx_status_t RkClk::ClockImplSetRate(uint32_t id, uint64_t hz) {
  const RkClkDesc* clk = Find(id);
  if (clk == nullptr || clk->mux_reg == 0) {
    return ZX_ERR_NOT_SUPPORTED;
  }
  uint32_t best_idx = 0;
  uint64_t best_diff = std::numeric_limits<uint64_t>::max();
  for (uint32_t i = 0; i < clk->parent_count; i++) {
    uint64_t diff = clk->parents[i] > hz ? clk->parents[i] - hz : hz - clk->parents[i];
    if (diff < best_diff) {
      best_diff = diff;
      best_idx = i;
    }
  }
  return ClockImplSetInput(id, best_idx);
}

zx_status_t RkClk::ClockImplGetRate(uint32_t id, uint64_t* out_current_rate) {
  const RkClkDesc* clk = Find(id);
  if (clk == nullptr) {
    return ZX_ERR_NOT_SUPPORTED;
  }
  if (clk->parent_count == 1) {
    *out_current_rate = clk->parents[0];
    return ZX_OK;
  }
  if (clk->mux_reg == 0) {
    return ZX_ERR_NOT_SUPPORTED;
  }
  uint32_t idx = 0;
  zx_status_t status = ClockImplGetInput(id, &idx);
  if (status != ZX_OK) {
    return status;
  }
  if (idx >= clk->parent_count) {
    return ZX_ERR_BAD_STATE;
  }
  *out_current_rate = clk->parents[idx];
  return ZX_OK;
}

zx_status_t RkClk::ClockImplSetInput(uint32_t id, uint32_t idx) {
  const RkClkDesc* clk = Find(id);
  if (clk == nullptr || clk->mux_reg == 0) {
    return ZX_ERR_NOT_SUPPORTED;
  }
  if (idx >= clk->parent_count) {
    return ZX_ERR_OUT_OF_RANGE;
  }
  const uint32_t mask = ((1u << clk->mux_width) - 1) << clk->mux_shift;
  const uint32_t value = idx << clk->mux_shift;
  fbl::AutoLock lock(&lock_);
  cru_mmio_.Write32(HiwordWrite(mask, value), clk->mux_reg);
  return ZX_OK;
}

zx_status_t RkClk::ClockImplGetNumInputs(uint32_t id, uint32_t* out) {
  const RkClkDesc* clk = Find(id);
  if (clk == nullptr) {
    return ZX_ERR_NOT_SUPPORTED;
  }
  *out = clk->parent_count;
  return ZX_OK;
}

zx_status_t RkClk::ClockImplGetInput(uint32_t id, uint32_t* out) {
  const RkClkDesc* clk = Find(id);
  if (clk == nullptr || clk->mux_reg == 0) {
    return ZX_ERR_NOT_SUPPORTED;
  }
  fbl::AutoLock lock(&lock_);
  const uint32_t mask = (1u << clk->mux_width) - 1;
  *out = (cru_mmio_.Read32(clk->mux_reg) >> clk->mux_shift) & mask;
  return ZX_OK;
}

void RkClk::DdkUnbind(ddk::UnbindTxn txn) { txn.Reply(); }

void RkClk::DdkRelease() { delete this; }

}  // namespace clk

static constexpr zx_driver_ops_t rk_clk_driver_ops = []() {
  zx_driver_ops_t ops = {};
  ops.version = DRIVER_OPS_VERSION;
  ops.bind = clk::RkClk::Create;
  return ops;
}();

ZIRCON_DRIVER(rk_clk, rk_clk_driver_ops, "zircon", "0.1");
