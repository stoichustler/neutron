# Porting

## Radxa ZERO 3W (RK3566)

`BOARD=rk3566`. U-Boot tree: `/media/zeus/neutrino/u-boot` (`radxa-zero3-rk3566_defconfig`).

<img src="../images/radxa-zero-3w.png" alt="ZERO 3W" width="65%">

### From U-Boot

| | |
|---|---|
| SoC | RK3566, 4× Cortex-A55, MPIDR `0,0x100,0x200,0x300` |
| DRAM | base `0`, max `0xf0000000`; size from DTB |
| Console | UART2 `0xfe660000`, DW 8250, `GIC_SPI 118` → IRQ 150, **1500000 8n1**, 24 MHz, `reg-shift=2` |
| GIC | v3, GICD `0xfd400000`, GICR `0xfd460000` |
| PSCI | `smc` |
| Timer | ARM generic, PPI 30 / 27, 24 MHz |
| stdout | `&uart2` (`rk3568-u-boot.dtsi`) |

### Boot

```sh
make config BOARD=rk3566
make -j
# out/core.rk3566/rk3566-boot-shim.bin
# out/core.rk3566/fuchsia.zbi
```

Addresses (`rk3568_common.h`): `kernel_addr_r=0x00280000`, `ramdisk_addr_r=0x0a200000`. Serial adapter: 1.5 Mbps. U-Boot already set UART2.

#### TFTP

```text
tftp ${kernel_addr_r} rk3566-boot-shim.bin
tftp ${ramdisk_addr_r} fuchsia.zbi
booti ${kernel_addr_r} ${ramdisk_addr_r}:${filesize} ${fdtcontroladdr}
```

#### eMMC / SD (`rkdeveloptool`)

Replaces the old crux/zeus GPT. `uboot` stays at LBA `0x4000` so the FIT already on the board is kept. idbloader is raw at `0x40`, not a GPT slot.

| NO | LBA | Size | Name | Image |
|----|-----|------|------|-------|
| 00 | `00004000` | 4 MiB | uboot | LK BL33 (`make lk PLATFORM=rk3566`) |
| 01 | `00006000` | 4 MiB | misc | reserved |
| 02 | `00008000` | 16 MiB | kernel | `rk3566-boot-shim.bin` |
| 03 | `00010000` | 128 MiB | ramdisk | `fuchsia.zbi` |
| 04 | `00050000` | grow | fvm | FVM (`FLASH_FVM=1`) |

```sh
# Maskrom: USB-C, hold MASKROM, plug in.
make flash BOARD=rk3566
# FLASH_GPT=0 to skip rewriting the table
# FLASH_RESET=0 to stay in Loader
# FLASH_STORAGE=1  eMMC    FLASH_STORAGE=2  SD
# FLASH_LK=0 to keep the existing uboot slot
# FLASH_UBOOT=/path/to/lk.bin  (default: out/lk/rk3566/lk.bin)
# If SPL wants a Rockchip header: loaderimage --pack --uboot lk.bin uboot.img 0x00a00000
```

Tool: `/media/beau/neutrino/rkdeveloptool`. Parameter: `boards/rk3566/parameter_gpt.txt`.
Flash notes: `/media/beau/neutrino/rkdeveloptool/neutron-rk3566/`.

```sh
sudo ./rkdeveloptool ld
sudo ./rkdeveloptool db loader/rk356x_spl_loader_ddr1056_v1.12.109_no_check_todly.bin
sudo ./rkdeveloptool gpt /media/beau/neutrino/neutron/boards/rk3566/parameter_gpt.txt
sudo ./rkdeveloptool ppt
sudo ./rkdeveloptool wlx kernel  out/core.rk3566/rk3566-boot-shim.bin
sudo ./rkdeveloptool wlx ramdisk out/core.rk3566/fuchsia.zbi
sudo ./rkdeveloptool rd
```

U-Boot after flash (`mmc 0` eMMC, `mmc 1` SD). Sector counts come from the image sizes; `make flash` prints the exact `bootcmd`.

```text
mmc dev 0
mmc read ${kernel_addr_r} 0x8000 <shim_sectors>
mmc read ${ramdisk_addr_r} 0x10000 <zbi_sectors>
booti ${kernel_addr_r} ${ramdisk_addr_r}:<zbi_bytes> ${fdtcontroladdr}
```

### In tree

```text
boot-shim.S::_start
        │  x0 = FDT from U-Boot
        ▼
boot-shim.c::boot_shim          board/rk3566/boot-shim-config.h
        │  UART2 / GICv3 / PSCI / timer / platform id
        ▼
physboot → zircon kernel        KDRV_DW8250_UART @ fe660000
        ▼
board driver rk3566             PDEV_VID_RADXA / PDEV_PID_RADXA_ZERO_3W
        │
        ├─ sysmem
        ├─ rk-clk               CRU @ fdd20000 (eMMC clocks)
        └─ emmc composite       dwcmshc @ fe310000 + CCLK/HCLK/ACLK/BCLK/TCLK
                ▼
        rk-sdhci → sdhci → sdmmc → gpt → fvm
```

| Path | |
|------|--|
| `zircon/kernel/target/arm64/board/rk3566/boot-shim-config.h` | ZBI items |
| `zircon/kernel/target/arm64/boot-shim/rk3566-uart.c` | shim `uart_pputc` |
| `src/devices/board/drivers/rk3566/` | platform-bus + sysmem + CRU + eMMC pdev |
| `src/devices/clock/drivers/rk-clk/` | CRU ClockImpl (Linux `clk-rk3568.c` / `clk-rk3588.c` eMMC) |
| `src/devices/block/drivers/rk-sdhci/` | dwcmshc glue (Linux `sdhci-of-dwcmshc.c`) |
| `boards/rk3566.gni` | `BOARD=rk3566` |

eMMC is `mmc@fe310000` (`rockchip,rk3568-dwcmshc`), not `dw_mmc-rockchip` (SD at `fe2b0000`). Identify muxes `CCLK_EMMC` to `xin24m`. HS 52 MHz, no HS200.

Not in tree yet: GPIO / USB / Wi-Fi / HDMI. Full PLL/CPU CRU tree is not in `rk-clk` yet.

---

EVERYDAY'S A HUSTLE
