// Copyright 2026 The Fuchsia Authors
//
// Use of this source code is governed by a MIT-style
// license that can be found in the LICENSE file or at
// https://opensource.org/licenses/MIT
//
// Radxa ZERO 3W (RK3566). Numbers from
// /media/zeus/neutrino/u-boot:
//   configs/radxa-zero3-rk3566_defconfig
//   arch/arm/dts/rk3568.dtsi
//   arch/arm/dts/rk3568-u-boot.dtsi
//   include/configs/rk3568_common.h

#define HAS_DEVICE_TREE 1
#define USE_DEVICE_TREE_CPU_COUNT 0
#define USE_DEVICE_TREE_GIC_VERSION 0
#define USE_DEVICE_TREE_TOP_OF_RAM 1
#define PRINT_DEVICE_TREE 0
#define PRINT_ZBI 0
#define REMOVE_KERNEL_FROM_ZBI 0
#define DEBUG_UART 1

// UART2: snps,dw-apb-uart @ fe660000, GIC_SPI 118, 1.5 Mbps, 24 MHz, shift 2.
#define RK3566_UART2_BASE 0xfe660000
#define RK3566_UART2_IRQ (32 + 118)

static const zbi_mem_range_t mem_config[] = {
    // TF-A / SPL at DRAM base 0 (CONFIG_SYS_SDRAM_BASE).
    {
        .type = ZBI_MEM_RANGE_RESERVED,
        .paddr = 0,
        .length = 0x00200000,
    },
    // SoC MMIO. GIC @ fd400000, UART2 @ fe660000.
    {
        .type = ZBI_MEM_RANGE_PERIPHERAL,
        .paddr = 0xf0000000,
        .length = 0x10000000,
    },
    // ZBI_MEM_RANGE_RAM comes from the DTB only (QEMU / lk2). A second
    // overlapping RAM arena made PmmArena::Init hang (WW, no X).
};

static const dcfg_simple_t uart_driver = {
    .mmio_phys = RK3566_UART2_BASE,
    .irq = RK3566_UART2_IRQ,
};

static const dcfg_arm_gicv3_driver_t gicv3_driver = {
    .mmio_phys = 0xfd400000,  // GICD
    .gicd_offset = 0,
    .gicr_offset = 0x60000,  // GICR @ fd460000
    .gicr_stride = 0x20000,
    .ipi_base = 0,
};

static const dcfg_arm_psci_driver_t psci_driver = {
    .use_hvc = false,  // method = "smc"
};

static const dcfg_arm_generic_timer_driver_t timer_driver = {
    .irq_phys = 30,
    .irq_virt = 27,
    .freq_override = 24000000,  // COUNTER_FREQUENCY
};

static const zbi_platform_id_t platform_id = {
    .vid = PDEV_VID_RADXA,
    .pid = PDEV_PID_RADXA_ZERO_3W,
    .board_name = "radxa-zero-3w",
};

static uint64_t top_of_ram = 0x40000000;

static void set_top_of_ram(uint64_t top) {
  if (top > top_of_ram) {
    top_of_ram = top;
  }
}

static void add_cpu_topology(zbi_header_t* zbi) {
  // Quad Cortex-A55. MPIDR Aff1 = cpu index (cpu@0, cpu@100, cpu@200, cpu@300).
#define TOPOLOGY_CPU_COUNT 4
  zbi_topology_node_t nodes[TOPOLOGY_CPU_COUNT];

  for (uint8_t index = 0; index < TOPOLOGY_CPU_COUNT; index++) {
    nodes[index] = (zbi_topology_node_t){
        .entity_type = ZBI_TOPOLOGY_ENTITY_PROCESSOR,
        .parent_index = ZBI_TOPOLOGY_NO_PARENT,
        .entity =
            {
                .processor =
                    {
                        .logical_ids = {index},
                        .logical_id_count = 1,
                        .flags = (uint16_t)(index == 0 ? ZBI_TOPOLOGY_PROCESSOR_PRIMARY : 0),
                        .architecture = ZBI_TOPOLOGY_ARCH_ARM,
                        .architecture_info =
                            {
                                .arm =
                                    {
                                        .cluster_1_id = index,
                                        .cpu_id = 0,
                                        .gic_id = 0,
                                    },
                            },
                    },
            },
    };
  }

  append_boot_item(zbi, ZBI_TYPE_CPU_TOPOLOGY, sizeof(zbi_topology_node_t), &nodes,
                   sizeof(zbi_topology_node_t) * TOPOLOGY_CPU_COUNT);
}

static void append_board_boot_item(zbi_header_t* bootdata) {
  add_cpu_topology(bootdata);

  const uint64_t crashlog_length = 0x10000;
  const zbi_nvram_t crashlog = {
      .base = top_of_ram - crashlog_length,
      .length = crashlog_length,
  };
  append_boot_item(bootdata, ZBI_TYPE_NVRAM, 0, &crashlog, sizeof(crashlog));

  append_boot_item(bootdata, ZBI_TYPE_KERNEL_DRIVER, KDRV_DW8250_UART, &uart_driver,
                   sizeof(uart_driver));
  append_boot_item(bootdata, ZBI_TYPE_KERNEL_DRIVER, KDRV_ARM_GIC_V3, &gicv3_driver,
                   sizeof(gicv3_driver));
  append_boot_item(bootdata, ZBI_TYPE_KERNEL_DRIVER, KDRV_ARM_PSCI, &psci_driver,
                   sizeof(psci_driver));
  append_boot_item(bootdata, ZBI_TYPE_KERNEL_DRIVER, KDRV_ARM_GENERIC_TIMER, &timer_driver,
                   sizeof(timer_driver));

  append_boot_item(bootdata, ZBI_TYPE_PLATFORM_ID, 0, &platform_id, sizeof(platform_id));
}
