---
name: neutron-agents
description: Project rules for the Neutron tree (Fuchsia OS port). Follow when editing, building, or reviewing this repository.
---

# Neutron

Fuchsia OS port to QEMU ARM64 and Rockchip RK35xx (Radxa ZERO 3W / RK3566 first; RK3588 is a stub). This is not upstream Fuchsia. Keep the port thin: board, boot, and SoC glue only.

Docs: [README.md](README.md), [proton/NEUTRON.md](proton/NEUTRON.md), [proton/reference/zircon/porting.md](proton/reference/zircon/porting.md), [proton/reference/zircon/bootstrap.md](proton/reference/zircon/bootstrap.md), [proton/DEBUG.md](proton/DEBUG.md). LK: [proton/lk/README.md](proton/lk/README.md), [proton/lk/AGENTS.md](proton/lk/AGENTS.md).

## Scope

Any **common** code change needs permission first. **Platform** code does not.

Platform (edit freely when the task is QEMU / Rockchip / this tree's wrapper):

- `boards/rk3566*`, `boards/rk3588*`, `boards/common/rockchip.gni`, `boards/qemu-arm64.gni`
- `src/devices/board/drivers/rk3566/`
- `zircon/kernel/target/arm64/board/rk3566/`
- `zircon/kernel/target/arm64/boot-shim/rk3566-uart.c`, `qemu-uart.c`
- `proton/lk/` except `proton/lk/tfa/` (TF-A is vendor; only `plat` for qemu/rockchip without asking)
- `Makefile`, `proton/make/lk.mk`, `proton/`

Common (ask first): generic Zircon, FIDL, GN/`build/`, products that are not Neutron-only, drivers that are not the RK/QEMU board driver, `third_party/`, `proton/lk/tfa/` outside qemu/rockchip `plat`.

Also:

- ARM64 only. `Makefile` rejects x64. Do not add x64 bring-up.
- Do not clone a toolchain into this tree. Fuchsia uses `prebuilt/`; LK uses `aarch64-none-elf-` on `PATH` (or `/home/beau/cc-toolchain`).
- Do not edit `out/`, `prebuilt/`, or `third_party/` unless the task says so.
- Do not run `make flash` or `make clobber` unless asked. Flash writes a physical board; clobber deletes all of `out/`.
- QEMU does **not** model RK silicon. `BOARD=rk3566` images that happen to boot in QEMU are the generic virtio graph, not an RK3566 model. Use `BOARD=qemu-arm64` for the emulator.

## Think Before Coding

- State assumptions. If several interpretations exist, present them; do not pick silently.
- Prefer the simpler approach. Push back when a change is overkill.
- If something is unclear, stop and ask.

## Simplicity First

- Minimum code that solves the request. No speculative features, abstractions, or configurability.
- No error handling for impossible cases.
- If 200 lines could be 50, rewrite.

## Surgical Changes

- Touch only what the request requires. Do not "improve" adjacent code, comments, or formatting.
- Match existing style. Mention unrelated dead code; do not delete it unless asked.
- Remove only unused symbols that *this* change created.

## Goal-Driven Execution

- Turn the task into a verifiable check, then loop until it passes.
- For multi-step work, state a short plan: step → verify.

## Build

Default is `core.qemu-arm64` (`out/core.qemu-arm64`). After `make config BOARD=...`, a plain `make` reuses that dir.

```sh
make config [PRODUCT=<product>] [BOARD=<board>]
make -j
make qemu                          # QEMU; builds if needed
make lk [platform=qemu|rk3566]     # BL33 (+ QEMU BL32) → out/lk/<platform>/
make flash BOARD=rk3566            # physical ZERO 3W only
```

| knob | values | default |
|------|--------|---------|
| `PRODUCT` | `core` `bringup` `minimal` `terminal` `speaker` `workstation_eng` | `core` |
| `BOARD` | `qemu-arm64` `arm64` `rk3566` `rk3588` `vim3` `as370` `av400` | `qemu-arm64` |
| `platform` (`make lk`) | `qemu` `rk3566` (`rk3588` not in tree yet) | from `BOARD`, else `qemu` |

`core` is the QEMU-usable image (netstack, sshd, ffx, pkg). `bringup` is bootfs-only. Do not use raw `fx` unless the Makefile cannot express the target; if you must, pass `--dir out/$PRODUCT.$BOARD`.

Verify tools with `make check-tools`. Status: `make status`.

## Layout

| path | |
|------|--|
| `boards/` `products/` | GN board/product; Makefile only accepts ARM64 boards |
| `zircon/kernel/` | Zircon; ARM64 boot-shim → physboot → `lk_main` |
| `src/devices/board/drivers/rk3566/` | platform-bus + sysmem (no CRU/GPIO/SDMMC/USB yet) |
| `proton/lk/` | BL32 Trusty (QEMU) + BL33 lkboot (QEMU and RK3566) |
| `proton/lk/tfa/` | Arm Trusted Firmware; QEMU FIP / RK3566 BL31+FIT |
| `proton/make/lk.mk` | `make lk` wrapper |
| `out/$PRODUCT.$BOARD/` | Fuchsia images (`*-boot-shim.bin`, `fuchsia.zbi`) |
| `out/lk/<platform>/` | `lk.bin` `lk.elf` `lk.img` (never build into `lk/`) |

Boot: [proton/reference/zircon/bootstrap.md](proton/reference/zircon/bootstrap.md). RK3566 numbers and GPT: [proton/reference/zircon/porting.md](proton/reference/zircon/porting.md). Crash PC/LR: [proton/DEBUG.md](proton/DEBUG.md).

## Style

Match the file you are in. Do not reformat unrelated lines.

- Fuchsia C/C++: repo-root `.clang-format` (Google, 100 cols, `PointerAlignment: Left`). Copyright banner: Fuchsia Authors; BSD in `src/`, MIT in `zircon/kernel/`.
- LK C: `proton/lk/.clang-format` (LLVM, 4-space, `PointerAlignment: Right`).
- Rust: `rustfmt.toml` (edition 2021).
- GN: existing `BUILD.gn` / `.gni` patterns; `import("//boards/common/rockchip.gni")` for RK boards.

## Verify

Name the check before coding, then run it.

- Fuchsia compile: `make -j` (or `make config BOARD=rk3566 && make -j` for RK).
- LK: `make lk platform=qemu` or `make lk platform=rk3566`; images must appear under `out/lk/<platform>/`.
- QEMU boot: `make qemu` only if the change affects the emulator path.
- Do not claim hardware flash succeeded unless `make flash` was actually run.
