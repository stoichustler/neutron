# LK (Little Kernel)

BL32 Trusty TEE and BL33 bootloader. QEMU virt ARM64 and RK3566.

- **BL32** `qemu-virt-arm64-trusty` (`app/trusty` + `lib/sm`) — S-EL1, secure DRAM `0x0e100000`
- **BL33 QEMU** `qemu-virt-arm64-lkboot` (`app/lkboot`) — `0x60000000`
- **BL33 RK3566** `rk3566-lkboot` — `0x00a00000` (U-Boot TEXT_BASE), eMMC GPT
- **bring-up** `qemu-virt-arm64-test` (`app/shell`) — LK alone in QEMU, no ATF

lkboot loads the Linux Image and ramdisk from firmware and chain-loads
them with the arm64 Linux boot protocol.

Upstream: <https://github.com/littlekernel/lk> (MIT). This tree is cut
down to ARM64 QEMU + a Rockchip placeholder. Do not clone a toolchain
into this tree.

## Role

```text
QEMU / RK3566
  │
  ▼
TFA  (proton/lk/tfa)  BL1/BL2/BL31
  ├── LK BL32  app/trusty   (QEMU)
  └── LK BL33  app/lkboot   EL2 after TFA
        └── linux-arm64-boot-shim → physboot
```

`make lk` writes `out/lk/<platform>/lk.img` (QEMU: `qemu_fw.bios`; RK: SPL FIT with BL31+LK).

`app/lkboot` loads kernel + ramdisk, writes `/chosen` `linux,initrd-*`,
then jumps. QEMU ATF has no `MTK_SIP_KERNEL_BOOT`, so LK stays at EL2
(VHE) and `arch_chain_load` enters the shim directly.

## DRAM layout (QEMU virt)

`MEMBASE` is `0x40000000`. `qemu-virt-arm64-lkboot` sets
`KERNEL_LOAD_OFFSET=0x20000000` (LK physical `0x60000000`) and
`MEMSIZE=0x40000000`. `WITH_SMP=0`.

| Physical address | Contents                         | Size window |
| ---------------- | -------------------------------- | ----------- |
| `0x0e100000`     | Trusty TEE (`lk.bin`, BL32)      | 14 MiB      |
| `0x40000000`     | DTB from ATF                     | 64 KiB      |
| `0x40200000`     | linux-arm64-boot-shim            | 16 MiB max  |
| `0x44000000`     | zircon.zbi (ramdisk)             | 64 MiB max  |
| `0x60000000`     | LK lkboot (`lk.bin`, BL33)       | from FIP    |

## Build

From the Neutron tree (images go to `out/lk/<platform>/`, not `lk/`):

```sh
make lk                      # platform from BOARD, else qemu
make lk platform=qemu        # BL33 + BL32 + TFA -> out/lk/qemu/lk.img
make lk platform=rk3566      # TFA BL31 + LK BL33 -> out/lk/rk3566/lk.img
```

Or inside `proton/lk/` (scratch `build-*` only):

```sh
make qemu-virt-arm64-lkboot
make qemu-virt-arm64-trusty
make rk3566-lkboot
```

## What stayed / what was dropped

Kept: `arch/arm64`, `platform/qemu-virt-arm`, `app/lkboot`, `app/trusty`,
`app/shell`, Trusty SM/IPC (`lib/sm`, `lib/trusty`, `lib/syscall`,
`services/smc`), GIC / PSCI / generic timer / PL011, `dev/uart/dwc8250`
(for RK), `platform/rockchip` and `target/rockchip` placeholders.

Dropped: every other CPU architecture, every other board (STM32, nRF,
RISC-V, x86, MediaTek, Amlogic, …), PCI/virtio/net/USB/FS/UEFI/Rust,
and the unused test apps. None of that is required for BL32/BL33.

`proton/lk/tfa/` is cut down the same way: QEMU virt + Rockchip RK3568/RK3588.

RK3566: `platform/rockchip` (UART2 DW8250, GICv3, eMMC PIO). SPL still
loads the uboot GPT slot; that image is now LK, not U-Boot. RK3588 is
a stub (`make lk platform=rk3588` fails until a project exists).

Build internals: [`AGENTS.md`](AGENTS.md).
