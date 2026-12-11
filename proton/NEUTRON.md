# NEUTRON

Fuchsia OS port to QEMU ARM64 and Rockchip RK35xx (Radxa ZERO 3W / RK3566 first).

```sh
make config [PRODUCT=<product>] [BOARD=<board>]
make -j
make qemu                          # QEMU virt
make lk platform=rk3566            # BL33 FIT → out/lk/rk3566/
make flash BOARD=rk3566            # ZERO 3W rockusb (VID 0x2207)
```

This directory is the port: LK BL32/BL33, the `make lk` wrapper, and notes.

| path | |
|------|--|
| [lk/](lk/) | Little Kernel BL32 Trusty (QEMU) + BL33 lkboot (QEMU and RK3566) |
| [make/lk.mk](make/lk.mk) | `make lk` / TFA pack |
| [reference/zircon/bootstrap.md](reference/zircon/bootstrap.md) | boot-shim → physboot → kernel |
| [reference/zircon/porting.md](reference/zircon/porting.md) | RK3566 numbers, GPT, flash |
| [reference/token-spend.md](reference/token-spend.md) | cheap Grok: session, effort, prompts |
| [DEBUG.md](DEBUG.md) | crash PC/LR → ELF |
| [reference/vim/vim.md](reference/vim/vim.md) | vim notes |

---

EVERYDAY'S A HUSTLE
