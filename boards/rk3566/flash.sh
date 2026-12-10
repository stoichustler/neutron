#!/usr/bin/env bash
# Flash Neutron RK3566 images with rkdeveloptool (Maskrom / Loader rockusb).
set -euo pipefail

ROOT="$(cd "$(dirname "$0")/../.." && pwd)"
PARAM="${PARAM:-$ROOT/boards/rk3566/parameter_gpt.txt}"
TOOL="${TOOL:-$(command -v rkdeveloptool || true)}"
RK_LOADER="${RK_LOADER:-$ROOT/prebuilt/rockchip/rk356x_spl_loader.bin}"
OUTDIR="${OUTDIR:-$ROOT/out/core.rk3566}"
FLASH_GPT="${FLASH_GPT:-1}"
FLASH_RESET="${FLASH_RESET:-1}"
FLASH_UBOOT="${FLASH_UBOOT:-}"
FLASH_FVM="${FLASH_FVM:-0}"
FLASH_STORAGE="${FLASH_STORAGE:-}"

KERNEL_LBA=0x8000
RAMDISK_LBA=0x10000

if [ "$(id -u)" -ne 0 ]; then
  exec sudo --preserve-env=PATH,TOOL,RK_LOADER,OUTDIR,PARAM,FLASH_GPT,FLASH_RESET,FLASH_UBOOT,FLASH_FVM,FLASH_STORAGE \
    "$0" "$@"
fi

die() { echo "error: $*" >&2; exit 1; }

if [ -z "$TOOL" ]; then
  TOOL="$(command -v rkdeveloptool || true)"
fi
if [ -z "$TOOL" ] || [ ! -x "$TOOL" ]; then
  die "rkdeveloptool not found. Install: apt install rkdeveloptool
       or build https://github.com/rockchip-linux/rkdeveloptool
         sudo apt install libudev-dev libusb-1.0-0-dev dh-autoreconf"
fi
[ -f "$PARAM" ] || die "GPT parameter not found: $PARAM"
[ -f "$RK_LOADER" ] || die "SPL loader not found: $RK_LOADER"
[ -d "$OUTDIR" ] || die "OUTDIR not found: $OUTDIR"

SHIM="$OUTDIR/rk3566-boot-shim.bin"
ZBI="$OUTDIR/fuchsia.zbi"
[ -f "$SHIM" ] || die "missing $SHIM (make config BOARD=rk3566 && make -j)"
[ -f "$ZBI" ] || die "missing $ZBI"

rk() {
  "$TOOL" "$@"
}

bytes() { stat -c%s "$1"; }
# Ceiling-divide file size to 512-byte sectors.
sectors() {
  local n
  n="$(bytes "$1")"
  echo $(( (n + 511) / 512 ))
}

shim_bytes="$(bytes "$SHIM")"
zbi_bytes="$(bytes "$ZBI")"
shim_sec="$(sectors "$SHIM")"
zbi_sec="$(sectors "$ZBI")"

echo "==> rkdeveloptool  ($TOOL)"
echo "    shim  $SHIM  ${shim_bytes} bytes  ${shim_sec} sectors"
echo "    zbi   $ZBI   ${zbi_bytes} bytes  ${zbi_sec} sectors"

ld_out="$(rk ld 2>/dev/null || true)"
echo "$ld_out"
echo "$ld_out" | grep -qiE 'Maskrom|Loader' || \
  die "no rockusb device. Hold MASKROM, plug USB-C, then retry."

if echo "$ld_out" | grep -qi Maskrom; then
  echo "==> download boot loader"
  rk db "$RK_LOADER"
  sleep 2
  rk ld || true
fi

if [ -n "$FLASH_STORAGE" ]; then
  echo "==> change storage  $FLASH_STORAGE  (1=EMMC 2=SD 9=SPINOR)"
  rk cs "$FLASH_STORAGE"
fi

if [ "$FLASH_GPT" = "1" ]; then
  echo "==> write GPT  $PARAM"
  rk gpt "$PARAM"
  rk ppt || true
fi

if [ -n "$FLASH_UBOOT" ]; then
  [ -f "$FLASH_UBOOT" ] || die "FLASH_UBOOT not found: $FLASH_UBOOT"
  echo "==> write uboot (LK FIT)  $FLASH_UBOOT"
  rk wlx uboot "$FLASH_UBOOT"
fi

echo "==> write kernel  $SHIM"
rk wlx kernel "$SHIM"
echo "==> write ramdisk  $ZBI"
rk wlx ramdisk "$ZBI"

if [ "$FLASH_FVM" = "1" ]; then
  fvm=""
  for cand in "$OUTDIR/fvm.blk" "$OUTDIR/fvm.sparse.blk" "$OUTDIR/fvm.fastboot.blk"; do
    [ -f "$cand" ] && fvm="$cand" && break
  done
  [ -n "$fvm" ] || die "FLASH_FVM=1 but no fvm*.blk in $OUTDIR"
  echo "==> write fvm  $fvm"
  rk wlx fvm "$fvm"
fi

echo "==> partition table"
rk ppt || true

hex_bytes=$(printf '0x%x' "$zbi_bytes")
hex_shim_sec=$(printf '0x%x' "$shim_sec")
hex_zbi_sec=$(printf '0x%x' "$zbi_sec")

cat <<EOF

LK BL33 (UART2 1500000 8n1) is in the uboot slot at LBA 0x4000, linked
at 0x00a00000 (same as U-Boot TEXT_BASE). After reset, LK reads GPT
kernel @ ${KERNEL_LBA} (${hex_shim_sec} sectors) and ramdisk @ ${RAMDISK_LBA}
(${hex_zbi_sec} sectors / ${hex_bytes} bytes) from eMMC and booti-jumps.

Serial: picocom -b 1500000 /dev/ttyUSB0

EOF

if [ "$FLASH_RESET" = "1" ]; then
  echo "==> reset device"
  rk rd
fi
