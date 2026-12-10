# LK as BL33 on Radxa ZERO 3W (RK3566). TFA enters this at EL2, same as QEMU.
# Linked at U-Boot TEXT_BASE 0x00a00000. Kernel + ramdisk from eMMC GPT.
LK_BOOTLOADER := 1
LK_FIRMWARE := rk
WITH_SMP := 0
KERNEL_LOAD_OFFSET := 0x00a00000
MEMSIZE := 0x40000000

MODULES += \
    app/lkboot \
    lib/version \

ARCH := arm64
ARM_CPU := cortex-a55
TARGET := rockchip
