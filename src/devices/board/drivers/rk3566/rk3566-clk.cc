// Copyright 2026 The Fuchsia Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include <fuchsia/hardware/platform/bus/c/banjo.h>
#include <lib/ddk/debug.h>
#include <lib/ddk/device.h>
#include <lib/ddk/metadata.h>
#include <lib/ddk/platform-defs.h>

#include <ddk/metadata/clock.h>
#include <soc/rk3568/rk3568-clk.h>

#include <iterator>

#include "rk3566.h"

namespace board_rk3566 {

zx_status_t Rk3566::ClockInit() {
  constexpr pbus_mmio_t kClkMmios[] = {
      {
          .base = rk3568::kCruBase,
          .length = rk3568::kCruSize,
      },
  };

  static const clock_id_t kClockIds[] = {
      {rk3568::kAclkEmmc}, {rk3568::kHclkEmmc}, {rk3568::kBclkEmmc},
      {rk3568::kCclkEmmc}, {rk3568::kTclkEmmc},
  };

  static const pbus_metadata_t kClkMetadata[] = {
      {
          .type = DEVICE_METADATA_CLOCK_IDS,
          .data_buffer = reinterpret_cast<const uint8_t*>(kClockIds),
          .data_size = sizeof(kClockIds),
      },
  };

  pbus_dev_t clk_dev = {};
  clk_dev.name = "rk-clk";
  clk_dev.vid = PDEV_VID_RADXA;
  clk_dev.pid = PDEV_PID_RADXA_ZERO_3W;
  clk_dev.did = kDidClock;
  clk_dev.mmio_list = kClkMmios;
  clk_dev.mmio_count = std::size(kClkMmios);
  clk_dev.metadata_list = kClkMetadata;
  clk_dev.metadata_count = std::size(kClkMetadata);

  zx_status_t status = pbus_.DeviceAdd(&clk_dev);
  if (status != ZX_OK) {
    zxlogf(ERROR, "%s: DeviceAdd failed %d", __func__, status);
    return status;
  }
  return ZX_OK;
}

}  // namespace board_rk3566
