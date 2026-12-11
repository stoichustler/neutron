// Copyright 2026 The Fuchsia Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef SRC_DEVICES_CLOCK_DRIVERS_RK_CLK_RK_CLK_H_
#define SRC_DEVICES_CLOCK_DRIVERS_RK_CLK_RK_CLK_H_

#include <fuchsia/hardware/clockimpl/cpp/banjo.h>
#include <lib/mmio/mmio.h>
#include <lib/zircon-internal/thread_annotations.h>

#include <ddktl/device.h>
#include <fbl/mutex.h>

namespace clk {

struct RkClkDesc {
  uint32_t id;
  uint32_t gate_reg;
  uint32_t gate_bit;  // SET_TO_DISABLE
  uint32_t mux_reg;   // 0 = gate only
  uint32_t mux_shift;
  uint32_t mux_width;
  const uint64_t* parents;
  uint32_t parent_count;
};

class RkClk;
using DeviceType = ddk::Device<RkClk, ddk::Unbindable>;

class RkClk : public DeviceType, public ddk::ClockImplProtocol<RkClk, ddk::base_protocol> {
 public:
  static zx_status_t Create(void* ctx, zx_device_t* parent);

  zx_status_t ClockImplEnable(uint32_t id);
  zx_status_t ClockImplDisable(uint32_t id);
  zx_status_t ClockImplIsEnabled(uint32_t id, bool* out_enabled);

  zx_status_t ClockImplSetRate(uint32_t id, uint64_t hz);
  zx_status_t ClockImplQuerySupportedRate(uint32_t id, uint64_t max_rate, uint64_t* out_best_rate);
  zx_status_t ClockImplGetRate(uint32_t id, uint64_t* out_current_rate);

  zx_status_t ClockImplSetInput(uint32_t id, uint32_t idx);
  zx_status_t ClockImplGetNumInputs(uint32_t id, uint32_t* out);
  zx_status_t ClockImplGetInput(uint32_t id, uint32_t* out);

  void DdkUnbind(ddk::UnbindTxn txn);
  void DdkRelease();

 protected:
  RkClk(zx_device_t* parent, ddk::MmioBuffer cru_mmio, const RkClkDesc* clocks, size_t clock_count)
      : DeviceType(parent),
        cru_mmio_(std::move(cru_mmio)),
        clocks_(clocks),
        clock_count_(clock_count) {}

 private:
  const RkClkDesc* Find(uint32_t id) const;
  uint32_t HiwordWrite(uint32_t mask, uint32_t value) const;

  fbl::Mutex lock_;
  ddk::MmioBuffer cru_mmio_ TA_GUARDED(lock_);
  const RkClkDesc* clocks_;
  size_t clock_count_;
};

}  // namespace clk

#endif  // SRC_DEVICES_CLOCK_DRIVERS_RK_CLK_RK_CLK_H_
