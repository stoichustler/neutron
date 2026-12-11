// Copyright 2026 The Fuchsia Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include <fuchsia/hardware/platform/bus/c/banjo.h>
#include <lib/ddk/binding.h>
#include <lib/ddk/debug.h>
#include <lib/ddk/device.h>
#include <lib/ddk/driver.h>
#include <lib/ddk/metadata.h>
#include <lib/ddk/platform-defs.h>
#include <zircon/hw/gpt.h>

#include <ddk/metadata/emmc.h>
#include <ddk/metadata/gpt.h>
#include <soc/rk3568/rk3568-clk.h>

#include <iterator>

#include "rk3566.h"

namespace board_rk3566 {

zx_status_t Rk3566::EmmcInit() {
  constexpr pbus_mmio_t kEmmcMmios[] = {
      {
          .base = kEmmcBase,
          .length = kEmmcSize,
      },
  };

  constexpr pbus_irq_t kEmmcIrqs[] = {
      {
          .irq = kEmmcIrq,
          .mode = ZX_INTERRUPT_MODE_LEVEL_HIGH,
      },
  };

  constexpr pbus_bti_t kEmmcBtis[] = {
      {
          .iommu_index = 0,
          .bti_id = BTI_EMMC,
      },
  };

  // [20261211] Rockchip GPT names, not Fuchsia type GUIDs. Map "fvm" so
  // fshost binds FVM/pkgfs on the grow partition.
  static const guid_map_t kGuidMap[] = {
      {"fvm", GUID_FVM_VALUE},
  };
  static_assert(std::size(kGuidMap) <= DEVICE_METADATA_GUID_MAP_MAX_ENTRIES);

  static const emmc_config_t kEmmcConfig = {
      .enable_trim = true,
      .mmc_only = true,  // On-board eMMC. SD slot (dw_mmc @ fe2b0000) is a later pdev.
  };

  static const pbus_metadata_t kEmmcMetadata[] = {
      {
          .type = DEVICE_METADATA_GUID_MAP,
          .data_buffer = reinterpret_cast<const uint8_t*>(kGuidMap),
          .data_size = sizeof(kGuidMap),
      },
      {
          .type = DEVICE_METADATA_EMMC_CONFIG,
          .data_buffer = reinterpret_cast<const uint8_t*>(&kEmmcConfig),
          .data_size = sizeof(kEmmcConfig),
      },
  };

  pbus_dev_t emmc_dev = {};
  emmc_dev.name = "emmc";
  emmc_dev.vid = PDEV_VID_RADXA;
  emmc_dev.pid = PDEV_PID_RADXA_ZERO_3W;
  emmc_dev.did = kDidSdhci;
  emmc_dev.mmio_list = kEmmcMmios;
  emmc_dev.mmio_count = std::size(kEmmcMmios);
  emmc_dev.irq_list = kEmmcIrqs;
  emmc_dev.irq_count = std::size(kEmmcIrqs);
  emmc_dev.bti_list = kEmmcBtis;
  emmc_dev.bti_count = std::size(kEmmcBtis);
  emmc_dev.metadata_list = kEmmcMetadata;
  emmc_dev.metadata_count = std::size(kEmmcMetadata);

  // Linux dts clock-names: core, bus, axi, block, timer.
  static constexpr zx_bind_inst_t kCclkMatch[] = {
      BI_ABORT_IF(NE, BIND_PROTOCOL, ZX_PROTOCOL_CLOCK),
      BI_MATCH_IF(EQ, BIND_CLOCK_ID, rk3568::kCclkEmmc),
  };
  static constexpr zx_bind_inst_t kHclkMatch[] = {
      BI_ABORT_IF(NE, BIND_PROTOCOL, ZX_PROTOCOL_CLOCK),
      BI_MATCH_IF(EQ, BIND_CLOCK_ID, rk3568::kHclkEmmc),
  };
  static constexpr zx_bind_inst_t kAclkMatch[] = {
      BI_ABORT_IF(NE, BIND_PROTOCOL, ZX_PROTOCOL_CLOCK),
      BI_MATCH_IF(EQ, BIND_CLOCK_ID, rk3568::kAclkEmmc),
  };
  static constexpr zx_bind_inst_t kBclkMatch[] = {
      BI_ABORT_IF(NE, BIND_PROTOCOL, ZX_PROTOCOL_CLOCK),
      BI_MATCH_IF(EQ, BIND_CLOCK_ID, rk3568::kBclkEmmc),
  };
  static constexpr zx_bind_inst_t kTclkMatch[] = {
      BI_ABORT_IF(NE, BIND_PROTOCOL, ZX_PROTOCOL_CLOCK),
      BI_MATCH_IF(EQ, BIND_CLOCK_ID, rk3568::kTclkEmmc),
  };
  static const device_fragment_part_t kCclkPart[] = {{std::size(kCclkMatch), kCclkMatch}};
  static const device_fragment_part_t kHclkPart[] = {{std::size(kHclkMatch), kHclkMatch}};
  static const device_fragment_part_t kAclkPart[] = {{std::size(kAclkMatch), kAclkMatch}};
  static const device_fragment_part_t kBclkPart[] = {{std::size(kBclkMatch), kBclkMatch}};
  static const device_fragment_part_t kTclkPart[] = {{std::size(kTclkMatch), kTclkMatch}};
  static const device_fragment_t kFragments[] = {
      {"core", std::size(kCclkPart), kCclkPart},
      {"bus", std::size(kHclkPart), kHclkPart},
      {"axi", std::size(kAclkPart), kAclkPart},
      {"block", std::size(kBclkPart), kBclkPart},
      {"timer", std::size(kTclkPart), kTclkPart},
  };

  // CompositeDeviceAdd forbids primary "pdev" (would spawn in pbus). nullptr
  // adds pdev as fragment 0 and starts rk-sdhci in a new driver host.
  zx_status_t status = pbus_.CompositeDeviceAdd(&emmc_dev, reinterpret_cast<uint64_t>(kFragments),
                                                std::size(kFragments), nullptr);
  if (status != ZX_OK) {
    zxlogf(ERROR, "%s: CompositeDeviceAdd failed %d", __func__, status);
    return status;
  }

  return ZX_OK;
}

}  // namespace board_rk3566
