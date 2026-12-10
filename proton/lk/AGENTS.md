---
name: neutron-lk
description: LK (Little Kernel) BL32/BL33 in the Neutron tree. Read with the repo-root AGENTS.md.
---

# LK

BL32 Trusty TEE and BL33 lkboot. ARM64 QEMU virt and RK3566 only. Upstream is a cut-down Little Kernel; do not restore dropped arches, boards, PCI/virtio/net/USB/FS/UEFI/Rust, or unused test apps.

Role, DRAM map, and what was dropped: [README.md](README.md). Neutron wrapper: [../make/lk.mk](../make/lk.mk).

## Build from Neutron

Always prefer the tree-root wrapper. Images go to `out/lk/<platform>/`, never `proton/lk/build-*` in a Neutron build.

```sh
make lk                      # platform from BOARD, else qemu
make lk platform=qemu        # BL33 + BL32 + TFA → out/lk/qemu/lk.img
make lk platform=rk3566      # TFA BL31 + LK BL33 FIT → out/lk/rk3566/lk.img
```

`platform=` is the user knob (`qemu` | `rk3566`). Do not pass `PLATFORM=` into `lk/`; that name is LK's SoC directory (`qemu-virt-arm`, `rockchip`). `rk3588` is listed in `make/lk.mk` but has no `project/rk3588-lkboot.mk` yet — adding that project is the bring-up, not a Makefile hack.

Toolchain: `aarch64-none-elf-` on `PATH`, or `/home/beau/cc-toolchain`. Do not clone a toolchain into this tree.

Inside `proton/lk/` (scratch `build-*` only, for local iteration):

```sh
make qemu-virt-arm64-lkboot
make qemu-virt-arm64-trusty
make rk3566-lkboot
```

Pass `BUILDROOT=` if you must; Neutron sets it to `out/lk/<platform>`. `IGNORE_LOCAL_MK=1` skips `local.mk` (toolchain prefix then has to be explicit).

## Make graph

`engine.mk` includes these as siblings ([make/include_diagram.txt](make/include_diagram.txt)): `project/$(PROJECT).mk`, `target/$(TARGET)/rules.mk` (sets `PLATFORM`), `platform/$(PLATFORM)/rules.mk`, `arch/$(ARCH)/rules.mk`, `top/rules.mk`, then `make/recurse.mk` (each module's `rules.mk` → `make/module.mk`), then `make/build.mk`.

A **project** is the user-facing product (`project/*.mk`). It sets `ARCH`, `TARGET`, `MODULES`, `KERNEL_LOAD_OFFSET`, `MEMSIZE`, `LK_BOOTLOADER` / `LK_TRUSTY_TEE`, and `LK_FIRMWARE` (`qemu` or `rk`).

| project | role |
|---------|------|
| `qemu-virt-arm64-lkboot` | BL33, `app/lkboot`, `LK_FIRMWARE=qemu` |
| `qemu-virt-arm64-trusty` | BL32 Trusty, S-EL1, 14 MiB |
| `qemu-virt-arm64-test` | LK alone + `app/shell`, no ATF |
| `rk3566-lkboot` | BL33 at `0x00a00000`, `LK_FIRMWARE=rk`, `TARGET=rockchip` |

New SoC: add `project/<name>-lkboot.mk`, `target/`, `platform/` (and a TFA pack path in `proton/make/lk.mk`). Do not overload `platform/rockchip` with a second chip's numbers.

## Modules

Every `rules.mk`:

```make
LOCAL_DIR := $(GET_LOCAL_DIR)
MODULE := $(LOCAL_DIR)
MODULE_SRCS += $(LOCAL_DIR)/foo.c
MODULE_DEPS += lib/fdt
include make/module.mk
```

- `MODULE_DEPS` pulls other modules into the link. `MODULE_WEAK_DEPS` is headers-only (`WITH_<mod>`); a name in both lists is an error.
- Do not set `MODULE_OBJS` or `OBJS`.
- `GLOBAL_DEFINES` is for the whole image; `MODULE_DEFINES` stays local.
- `app/lkboot` compiles `firmware-$(LK_FIRMWARE).c` (`firmware-qemu.c` / `firmware-rk.c`). Payload type is from magic (ARM64 Linux Image / ZBI), not a filename.

## Images Neutron packs

| platform | TFA | output |
|----------|-----|--------|
| qemu | `PLAT=qemu` `SPD=trusty` `BL32=lk-tee.bin` `BL33=lk.bin` → `qemu_fw.bios` | `out/lk/qemu/lk.img` |
| rk3566 | `PLAT=rk3568 bl31`; `scripts/pack-rk-fit.py` (BL31 ELF PT_LOAD + `lk.bin`) | `out/lk/rk3566/lk.img` (flash this, not raw `lk.bin`) |

Do not `objcopy -O binary` BL31; pmusram sits in a hole. Flash `lk.img` into the GPT `uboot` slot so SPL sees FDT magic.

`tfa/` is a cut-down TF-A: `PLAT=qemu` and `PLAT=rk3568`/`rk3588` only. Do not restore other `plat/` vendors. Do not vendor a second TF-A tree.

## Style

`.clang-format`: LLVM, 4-space, `PointerAlignment: Right`, 100 cols. Format only lines you change (`scripts/codestyle`). Fuchsia kernel/driver style does not apply here.

## Do not

- Clone a compiler into `proton/lk/`.
- Leave `build-*` at the Neutron root; Neutron uses `out/lk/`.
- Re-add dropped platforms "for completeness".
- Treat QEMU as an RK3566 model.
- Flatten BL31 to a raw binary when packing FIT.
