# Boards

The concept of a board comes from a circuit board with various integrated
circuits mounted on it and the usage herein generally refers to a System on
a Chip (SoC) board. This concept also extends to logical (or virtual) boards for
which there is no physical board.

Common boards are based on arm64 or x64 CPUs. For convenience, this directory
contains `arm64.gni` and `x64.gni` which are imported into other `<board>.gni`
files.

ARM64 boards used by the top-level `Makefile`:

* `qemu-arm64` / `arm64` — QEMU virt (`make qemu`, default product is `core`)
* `rk3566`, `rk3588` — Rockchip SBC placeholders; they compile the generic
  ARM64 graph until SoC board drivers land under `//src/devices/board/drivers/`
* `vim3`, `as370`, `av400` — existing physical ARM64 boards in this tree

Further details can be found at
[Boards and Products](https://fuchsia.dev/fuchsia-src/concepts/build_system/boards_and_products?hl=en)
