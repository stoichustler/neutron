// Copyright 2026 The Fuchsia Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef SRC_DEVICES_BOARD_DRIVERS_RK3566_RK3566_H_
#define SRC_DEVICES_BOARD_DRIVERS_RK3566_RK3566_H_

#include <fuchsia/hardware/platform/bus/cpp/banjo.h>
#include <stdint.h>
#include <threads.h>

#include <ddktl/device.h>

namespace board_rk3566 {

enum {
  BTI_SYSMEM,
  BTI_EMMC,
};

// [20261211] pdev DIDs. Match fuchsia.radxa.platform DID.SDHCI / DID.CLOCK.
inline constexpr uint32_t kDidSdhci = 0x02;
inline constexpr uint32_t kDidClock = 0x03;

// RK3566 eMMC is dwcmshc (SDHCI), not dw_mmc. Linux: mmc@fe310000,
// compatible = "rockchip,rk3568-dwcmshc". GIC_SPI 19.
inline constexpr uint32_t kEmmcBase = 0xfe310000;
inline constexpr uint32_t kEmmcSize = 0x10000;
inline constexpr uint32_t kEmmcIrq = 32 + 19;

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
  zx_status_t ClockInit();
  zx_status_t EmmcInit();

  const ddk::PBusProtocolClient pbus_;
  thrd_t thread_;
};

}  // namespace board_rk3566

#endif  // SRC_DEVICES_BOARD_DRIVERS_RK3566_RK3566_H_
