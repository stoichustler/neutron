# Rockchip (RK3566)

BL33 at U-Boot `CONFIG_SYS_TEXT_BASE` `0x00a00000`. SPL (idbloader) still
loads the `uboot` GPT slot; `make flash` writes LK there.

| | |
|--|--|
| UART2 | DW8250 `0xfe660000`, SPI 118, 1.5 Mbps (left as SPL programmed it) |
| GIC | v3, GICD `0xfd400000`, GICR `0xfd460000` |
| DRAM | phys 0, mapped at `KERNEL_BASE` |
| eMMC | SDHCI `0xfe310000`, PIO CMD17/18 (Fuchsia: `rk-sdhci`) |
| kernel slot | GPT `LKBOOT_KERNEL_PART` (default `kernel`) LBA `0x8000` → `0x00280000` |
| ramdisk slot | GPT `LKBOOT_RAMDISK_PART` (default `ramdisk`) LBA `0x10000` → `0x0a200000` |

Payload type is from magic (ARM64 Linux Image / ZBI), not a hardcoded filename. GPT names can be overridden:

```sh
make lk platform=rk3566 LKBOOT_KERNEL_PART=boot LKBOOT_RAMDISK_PART=initrd
```

```sh
make lk platform=rk3566   # TFA BL31 + LK BL33 -> out/lk/rk3566/lk.img
make flash BOARD=rk3566 FLASH_LK=1
```

SPL looks for FDT magic (`d00dfeed`) at GPT `uboot` LBA `0x4000`. Flash `lk.img` (ATF firmware + LK loadable), not raw `lk.bin`.

Host tools on PATH: `mkimage` (`apt install u-boot-tools`), `rkdeveloptool`.
Loader stays in `prebuilt/rockchip/rk356x_spl_loader.bin`.

RK3588: add `project/rk3588-lkboot.mk` when the SoC numbers land.
