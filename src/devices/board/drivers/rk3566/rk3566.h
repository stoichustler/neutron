// Copyright 2026 The Fuchsia Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef SRC_DEVICES_BOARD_DRIVERS_RK3566_RK3566_H_
#define SRC_DEVICES_BOARD_DRIVERS_RK3566_RK3566_H_

#include <fuchsia/hardware/platform/bus/cpp/banjo.h>
#include <threads.h>

#include <ddktl/device.h>

namespace board_rk3566 {

enum {
  BTI_SYSMEM,
};

class Rk3566 : public ddk::Device<Rk3566> {
 public:
  Rk3566(zx_device_t* parent, const ddk::PBusProtocolClient& pbus)
      : ddk::Device<Rk3566>(parent), pbus_(pbus) {}

  static zx_status_t Create(void* ctx, zx_device_t* parent);

  void DdkRelease() { delete this; }

 private:
  zx_status_t Start();
  int Thread();
  zx_status_t SysmemInit();

  const ddk::PBusProtocolClient pbus_;
  thrd_t thread_;
};

}  // namespace board_rk3566

#endif  // SRC_DEVICES_BOARD_DRIVERS_RK3566_RK3566_H_
