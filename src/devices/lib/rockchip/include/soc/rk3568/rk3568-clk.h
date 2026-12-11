// Copyright 2026 The Fuchsia Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef SRC_DEVICES_LIB_ROCKCHIP_INCLUDE_SOC_RK3568_RK3568_CLK_H_
#define SRC_DEVICES_LIB_ROCKCHIP_INCLUDE_SOC_RK3568_RK3568_CLK_H_

#include <stdint.h>

namespace rk3568 {

// Linux include/dt-bindings/clock/rk3568-cru.h (CRU, not PMUCRU).
inline constexpr uint32_t kAclkEmmc = 121;
inline constexpr uint32_t kHclkEmmc = 122;
inline constexpr uint32_t kBclkEmmc = 123;
inline constexpr uint32_t kCclkEmmc = 124;
inline constexpr uint32_t kTclkEmmc = 125;

inline constexpr uint32_t kCruBase = 0xfdd20000;
inline constexpr uint32_t kCruSize = 0x1000;

// clk.h: RK3568_CLKSEL_CON(x) = 0x100 + 4x, RK3568_CLKGATE_CON(x) = 0x300 + 4x
inline constexpr uint32_t ClkselCon(uint32_t x) { return 0x100 + 4 * x; }
inline constexpr uint32_t ClkgateCon(uint32_t x) { return 0x300 + 4 * x; }

}  // namespace rk3568

#endif  // SRC_DEVICES_LIB_ROCKCHIP_INCLUDE_SOC_RK3568_RK3568_CLK_H_
