// Copyright 2026 The Fuchsia Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "rk3566.h"

#include <lib/ddk/debug.h>
#include <lib/ddk/device.h>
#include <lib/ddk/driver.h>
#include <lib/ddk/platform-defs.h>
#include <zircon/status.h>
#include <zircon/threads.h>

#include <fbl/alloc_checker.h>

#include "src/devices/board/drivers/rk3566/rk3566-bind.h"

namespace board_rk3566 {

zx_status_t Rk3566::Create(void* ctx, zx_device_t* parent) {
  ddk::PBusProtocolClient pbus(parent);
  if (!pbus.is_valid()) {
    zxlogf(ERROR, "%s: Failed to get ZX_PROTOCOL_PBUS", __func__);
    return ZX_ERR_NO_RESOURCES;
  }

  fbl::AllocChecker ac;
  auto board = fbl::make_unique_checked<Rk3566>(&ac, parent, pbus);
  if (!ac.check()) {
    return ZX_ERR_NO_MEMORY;
  }

  zx_status_t status;
  if ((status = board->DdkAdd("rk3566", DEVICE_ADD_NON_BINDABLE)) != ZX_OK) {
    zxlogf(ERROR, "%s: DdkAdd failed %s", __func__, zx_status_get_string(status));
    return status;
  }

  if ((status = board->Start()) != ZX_OK) {
    return status;
  }

  __UNUSED auto* dummy = board.release();
  return ZX_OK;
}

zx_status_t Rk3566::Start() {
  auto cb = [](void* arg) -> int { return reinterpret_cast<Rk3566*>(arg)->Thread(); };
  int rc = thrd_create_with_name(&thread_, cb, this, "rk3566");
  return thrd_status_to_zx_status(rc);
}

int Rk3566::Thread() {
  zx_status_t status = SysmemInit();
  if (status != ZX_OK) {
    zxlogf(ERROR, "%s: SysmemInit() failed %s", __func__, zx_status_get_string(status));
    return thrd_error;
  }

  status = ClockInit();
  if (status != ZX_OK) {
    zxlogf(ERROR, "%s: ClockInit() failed %s", __func__, zx_status_get_string(status));
    return thrd_error;
  }

  status = EmmcInit();
  if (status != ZX_OK) {
    zxlogf(ERROR, "%s: EmmcInit() failed %s", __func__, zx_status_get_string(status));
    return thrd_error;
  }
  return 0;
}

}  // namespace board_rk3566

static constexpr zx_driver_ops_t driver_ops = []() {
  zx_driver_ops_t ops = {};
  ops.version = DRIVER_OPS_VERSION;
  ops.bind = board_rk3566::Rk3566::Create;
  return ops;
}();

ZIRCON_DRIVER(rk3566, driver_ops, "zircon", "0.1");
