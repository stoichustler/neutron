/*
 * Copyright (c) 2026 The Fuchsia Authors
 *
 * Use of this source code is governed by a MIT-style
 * license that can be found in the LICENSE file or at
 * https://opensource.org/licenses/MIT
 *
 * Radxa ZERO 3W / RK3566. Numbers from U-Boot rk3568_common.h and rk3568.dtsi.
 */
#pragma once

/* TFA TZRAM is [0, 1MiB). NS access there is a Synchronous External abort. */
#define MEMORY_BASE_PHYS     0x00200000UL
#define MEMORY_APERTURE_SIZE 0x3fe00000UL

#define PERIPHERAL_BASE_PHYS 0xf0000000UL
#define PERIPHERAL_BASE_SIZE 0x10000000UL
#define PERIPHERAL_BASE_VIRT (KERNEL_BASE + PERIPHERAL_BASE_PHYS)

#define UART2_BASE_PHYS 0xfe660000UL
#define UART2_BASE      (KERNEL_BASE + UART2_BASE_PHYS)
#define UART2_IRQ       (32 + 118) /* GIC_SPI 118 */

#define GICD_BASE_PHYS 0xfd400000UL
#define GICR_BASE_PHYS 0xfd460000UL
#define GICC_BASE_PHYS 0xfd800000UL
#define GICD_SIZE      0x10000UL
#define GICR_SIZE      (0x20000UL * 8) /* GICv3, 8 frames */

#define EMMC_BASE_PHYS 0xfe310000UL
#define EMMC_BASE      (KERNEL_BASE + EMMC_BASE_PHYS)

#define ARM_GENERIC_TIMER_VIRTUAL_INT  27
#define ARM_GENERIC_TIMER_PHYSICAL_INT 30
#define COUNTER_FREQUENCY              24000000

#define MAX_INT 256

/* Same load addresses U-Boot uses on this SoC (rk3568_common.h). */
#define LKBOOT_KERNEL_PHYS  0x00280000UL
#define LKBOOT_KERNEL_MAX   0x01000000UL /* 16 MiB */
#define LKBOOT_RAMDISK_PHYS 0x0a200000UL
#define LKBOOT_RAMDISK_MAX  0x08000000UL /* 128 MiB */
#define LKBOOT_DTB_MAX      0x00010000UL
