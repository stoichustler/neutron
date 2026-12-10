/*
 * Copyright (c) 2026 The Fuchsia Authors
 *
 * Use of this source code is governed by a MIT-style
 * license that can be found in the LICENSE file or at
 * https://opensource.org/licenses/MIT
 */
#include <platform/rk3566.h>

#include <arch/arm64.h>
#include <dev/interrupt/arm_gic.h>
#include <dev/power/psci.h>
#include <dev/timer/arm_generic.h>
#include <dev/uart/dwc8250.h>
#include <lk/reg.h>
#if WITH_KERNEL_VM
#include <kernel/vm.h>
#endif
#include <lib/fdtwalk.h>
#include <libfdt.h>
#include <lk/debug.h>
#include <lk/err.h>
#include <lk/init.h>
#include <platform.h>
#include <stdint.h>
#include <string.h>

#include <platform/mmc.h>

extern const uint8_t rk3566_dtb[];
extern const uint8_t rk3566_dtb_end[];

#if WITH_KERNEL_VM
static pmm_arena_t ram_arena = {
    .name = "sdram",
    .base = MEMORY_BASE_PHYS,
    .size = MEMORY_APERTURE_SIZE,
    .flags = PMM_ARENA_FLAG_KMAP,
};

struct mmu_initial_mapping mmu_initial_mappings[] = {
    {
        .phys = MEMORY_BASE_PHYS,
        .virt = KERNEL_BASE + MEMORY_BASE_PHYS,
        .size = MEMORY_APERTURE_SIZE,
        .flags = 0,
        .name = "memory",
    },
    {
        .phys = PERIPHERAL_BASE_PHYS,
        .virt = PERIPHERAL_BASE_VIRT,
        .size = PERIPHERAL_BASE_SIZE,
        .flags = MMU_INITIAL_MAPPING_FLAG_DEVICE,
        .name = "peripherals",
    },
    {0},
};
#endif

static uint8_t fdt_buf[LKBOOT_DTB_MAX] __ALIGNED(8);
static const void *fdt;

extern uint64_t arm64_boot_args[4];

const void *get_fdt(void) {
    return fdt;
}

void platform_early_init(void) {
    const struct dwc8250_config uart_config = {
        .base = UART2_BASE,
        .irq = UART2_IRQ,
        .flag = DWC8250_FLAG_DEBUG_UART,
        .reg_style = DWC8250_REG_32,
    };

    dwc8250_init_early(0, &uart_config);
    arm_generic_timer_init(ARM_GENERIC_TIMER_VIRTUAL_INT, COUNTER_FREQUENCY);

    {
        size_t n = (size_t)(rk3566_dtb_end - rk3566_dtb);

        if (n > sizeof(fdt_buf)) {
            n = sizeof(fdt_buf);
        }
        memcpy(fdt_buf, rk3566_dtb, n);
        fdt = fdt_buf;
        dprintf(ALWAYS, "lkboot: using embedded dtb (%zu bytes)\n", n);
    }

#if WITH_KERNEL_VM
    pmm_add_arena(&ram_arena);
#endif
}

void platform_postvm_init(uint level) {
    (void)level;
    arm_gic_init();
}

LK_INIT_HOOK(platform_postvm_init, platform_postvm_init, LK_INIT_LEVEL_VM);

void platform_init(void) {
    dwc8250_init(0);
    if (rk_mmc_init() != NO_ERROR) {
        dprintf(INFO, "rk3566: eMMC not ready (SPL may not have left it on)\n");
    }
#if WITH_SMP
    if (fdt) {
        fdtwalk_setup_cpus_arm(fdt);
    }
#endif
}

void platform_halt(platform_halt_action suggested_action, platform_halt_reason reason) {
    platform_halt_default(suggested_action, reason, &psci_system_reset, &psci_system_off);
}
