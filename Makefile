# ARM64 build wrapper for this Fuchsia tree.
#
# Default: core.qemu-arm64
#   core = FVM + netstack + sshd + ffx + pkg + diagnostics (QEMU-usable services)
#   bringup stays the bootfs-only kernel/driver image; pass PRODUCT=bringup if needed.
# Later: BOARD=rk3566 or rk3588 once those SBCs are ported.

ROOT := $(abspath $(dir $(lastword $(MAKEFILE_LIST))))
FX   := $(ROOT)/scripts/fx

# Product and board. Only ARM64 boards are accepted.
PRODUCT ?= core
BOARD   ?= qemu-arm64
RELEASE ?= 0

# Extra args forwarded to `fx set` / `fx build` / `fx qemu`.
SET_ARGS   ?=
NINJA_ARGS ?=
TARGETS    ?=
QEMU_ARGS  ?=
QEMU_MEM   ?= 8192
QEMU_SMP   ?= 4
# User-mode NIC + virtio (block/net). Override with QEMU_ARGS= to drop them.
QEMU_DEFAULT_ARGS ?= -n -V

# Many //prebuilt files are CIPD symlinks into .cipd/. If that cache is gone,
# skip prebuilt test manifests so gn gen still succeeds for ARM64 bringup.
ifneq ($(shell test -e "$(ROOT)/prebuilt/third_party/web_engine_tests/arch/arm64/common_tests_manifest.json" && echo yes),yes)
SET_ARGS += --args=skip_missing_prebuilt_test_manifests=true
endif

JOBS ?= $(shell nproc 2>/dev/null || echo 0)

OUTDIR  ?= out/$(PRODUCT).$(BOARD)
ABS_OUT := $(ROOT)/$(OUTDIR)
ARGS_GN := $(ABS_OUT)/args.gn

ARM64_BOARDS := qemu-arm64 arm64 vim3 as370 av400 rk3566 rk3588
EMU_BOARDS   := qemu-arm64 arm64
PRODUCTS     := bringup core minimal terminal speaker workstation_eng

.DEFAULT_GOAL := all

.PHONY: all help config reconfig build images qemu qemu-gui qemu-kvm \
        qemu-net qemu-tap qemu-serial qemu-nobuild clean distclean clobber \
        cleandead status list-products list-boards check-tools use

help:
	@printf '%s\n' \
	'ARM64 Fuchsia build (QEMU now; RK3566 / RK3588 later)' \
	'' \
	'Configuration (override on the command line):' \
	'  PRODUCT     core | bringup | minimal | terminal | speaker | workstation_eng' \
	'              default: core  (network, ssh, ffx, pkg; not bootfs-only bringup)' \
	'  BOARD       qemu-arm64 | arm64 | vim3 | as370 | av400 | rk3566 | rk3588' \
	'              default: qemu-arm64' \
	'  RELEASE     0 | 1     (1 => --release / is_debug=false)' \
	'  OUTDIR      default: out/$$(PRODUCT).$$(BOARD)' \
	'  JOBS        ninja parallelism (default: nproc)' \
	'  SET_ARGS    extra `fx set` flags, e.g. SET_ARGS='"'"'--with //build/bundles:tools'"'" \
	'  TARGETS     extra ninja/fx build targets' \
	'  QEMU_ARGS   extra flags for `fx qemu` / run-zircon' \
	'  QEMU_MEM    QEMU RAM in MiB (default 8192)' \
	'  QEMU_SMP    QEMU vCPU count (default 4)' \
	'' \
	'Targets:' \
	'  make / make build   configure if needed, then compile' \
	'  make config         run `fx set` (gn gen) for PRODUCT.BOARD' \
	'  make reconfig       force `fx set` even if args.gn exists' \
	'  make images         same as build (product images + default graph)' \
	'  make qemu           boot in QEMU (nographic + virtio NIC; builds images if needed)' \
	'  make qemu-nobuild   QEMU without compiling first' \
	'  make qemu-gui       QEMU with graphical console' \
	'  make qemu-kvm       QEMU with KVM (ARM host only)' \
	'  make qemu-tap       QEMU with tun/tap (host can SSH; needs qemu TAP iface)' \
	'  make qemu-serial    QEMU serial only (no emulated NIC)' \
	'  make clean          gn clean (keeps args.gn, deletes compile outputs)' \
	'  make cleandead      drop stale ninja outputs' \
	'  make distclean      delete $$(OUTDIR)' \
	'  make clobber        delete the entire out/ tree' \
	'  make status         print current args.gn / out dir' \
	'  make list-products  list product .gni names' \
	'  make list-boards    list board .gni names (ARM64 highlighted)' \
	'  make check-tools    verify gn/ninja/clang/qemu prebuilts exist' \
	'  make use            point //.fx-build-dir at $$(OUTDIR)' \
	'' \
	'Typical QEMU (core services):' \
	'  make config' \
	'  make -j$$(nproc)' \
	'  make qemu' \
	'' \
	'Kernel-only image:' \
	'  make config PRODUCT=bringup' \
	'' \
	'SBC port (after board drivers exist):' \
	'  make config BOARD=rk3566' \
	'  make' \
	'  # then flash/netboot; QEMU does not emulate RK silicon'

all: build

# Reject x64 boards and missing product/board files before touching fx.
check-arm64:
	@if ! echo " $(ARM64_BOARDS) " | grep -q " $(BOARD) "; then \
	  echo "error: BOARD=$(BOARD) is not an ARM64 board."; \
	  echo "       allowed: $(ARM64_BOARDS)"; \
	  echo "       x64 boards are out of scope for this Makefile."; \
	  exit 1; \
	fi
	@if [ ! -f "$(ROOT)/boards/$(BOARD).gni" ]; then \
	  echo "error: boards/$(BOARD).gni does not exist."; \
	  exit 1; \
	fi
	@if [ ! -f "$(ROOT)/products/$(PRODUCT).gni" ]; then \
	  echo "error: products/$(PRODUCT).gni does not exist."; \
	  echo "       try: $(PRODUCTS)"; \
	  exit 1; \
	fi
	@if [ ! -x "$(FX)" ]; then \
	  echo "error: $(FX) is missing or not executable."; \
	  exit 1; \
	fi

do-config: check-arm64
	@echo "==> fx set $(PRODUCT).$(BOARD)  (dir=$(OUTDIR))"
	@$(FX) --dir "$(OUTDIR)" set "$(PRODUCT).$(BOARD)" \
	  $(if $(filter 1 true,$(RELEASE)),--release) \
	  $(SET_ARGS)

$(ARGS_GN):
	@$(MAKE) --no-print-directory do-config \
	  PRODUCT="$(PRODUCT)" BOARD="$(BOARD)" RELEASE="$(RELEASE)" \
	  OUTDIR="$(OUTDIR)" SET_ARGS="$(SET_ARGS)"

config: do-config

reconfig: do-config

use: $(ARGS_GN)
	@$(FX) --dir "$(OUTDIR)" set-build-dir "$(OUTDIR)"

build: check-arm64 $(ARGS_GN)
	@echo "==> fx build  (dir=$(OUTDIR))"
	@$(FX) --dir "$(OUTDIR)" build \
	  $(if $(filter-out 0,$(JOBS)),-j$(JOBS)) \
	  $(NINJA_ARGS) $(TARGETS)

images: build

# Physical RK boards still inherit the qemu-arm64 virtio graph today, so QEMU
# can boot that generic payload. It is not an RK3566/RK3588 model.
run-qemu: $(ARGS_GN)
	@if ! echo " $(EMU_BOARDS) " | grep -q " $(BOARD) "; then \
	  echo "note: BOARD=$(BOARD) is a physical ARM64 target."; \
	  echo "      QEMU boots the generic virtio payload from boards/arm64.gni."; \
	  echo "      It does not emulate RK3566/RK3588 silicon."; \
	fi
	@echo "==> fx qemu  (dir=$(OUTDIR))"
	@$(FX) --dir "$(OUTDIR)" qemu \
	  $(QEMU_BUILD_FLAG) \
	  -m "$(QEMU_MEM)" -s "$(QEMU_SMP)" \
	  $(QEMU_DEFAULT_ARGS) $(QEMU_ARGS)

qemu: QEMU_BUILD_FLAG :=
qemu: run-qemu

qemu-nobuild: QEMU_BUILD_FLAG := --no-build
qemu-nobuild: run-qemu

qemu-gui: QEMU_ARGS += -g
qemu-gui: qemu

qemu-kvm: QEMU_ARGS += -k
qemu-kvm: qemu

qemu-net: qemu

qemu-tap: QEMU_DEFAULT_ARGS := -N -V
qemu-tap: qemu

qemu-serial: QEMU_DEFAULT_ARGS :=
qemu-serial: qemu

clean: check-arm64
	@if [ ! -f "$(ARGS_GN)" ]; then \
	  echo "nothing to clean: $(OUTDIR) is not configured"; \
	else \
	  echo "==> fx clean  (dir=$(OUTDIR))"; \
	  $(FX) --dir "$(OUTDIR)" clean; \
	fi

cleandead: check-arm64
	@if [ ! -f "$(ARGS_GN)" ]; then \
	  echo "nothing to clean: $(OUTDIR) is not configured"; \
	else \
	  $(FX) --dir "$(OUTDIR)" cleandead; \
	fi

distclean:
	@echo "==> rm -rf $(OUTDIR)"
	@rm -rf "$(ABS_OUT)"

clobber:
	@echo "==> rm -rf $(ROOT)/out"
	@rm -rf "$(ROOT)/out"

status:
	@if [ ! -f "$(ARGS_GN)" ]; then \
	  echo "not configured: $(OUTDIR)"; \
	  echo "run: make config PRODUCT=$(PRODUCT) BOARD=$(BOARD)"; \
	else \
	  echo "Makefile: PRODUCT=$(PRODUCT) BOARD=$(BOARD) OUTDIR=$(OUTDIR) RELEASE=$(RELEASE)"; \
	  echo "args.gn:"; \
	  sed -n '1,80p' "$(ARGS_GN)"; \
	fi

list-products:
	@$(FX) list-products

list-boards:
	@echo "ARM64 boards accepted by this Makefile:"
	@for b in $(ARM64_BOARDS); do \
	  if [ -f "$(ROOT)/boards/$$b.gni" ]; then \
	    echo "  $$b"; \
	  else \
	    echo "  $$b  (missing boards/$$b.gni)"; \
	  fi; \
	done
	@echo
	@echo "All boards in //boards:"
	@$(FX) list-boards

check-tools:
	@host="linux-x64"; \
	fail=0; \
	for p in \
	  "prebuilt/third_party/gn/$$host/gn" \
	  "prebuilt/third_party/ninja/$$host/ninja" \
	  "prebuilt/third_party/clang/$$host/bin/clang" \
	  "prebuilt/third_party/qemu/$$host/bin/qemu-system-aarch64"; do \
	  if [ -x "$(ROOT)/$$p" ]; then \
	    echo "ok   $$p"; \
	  else \
	    echo "MISS $$p"; \
	    fail=1; \
	  fi; \
	done; \
	exit $$fail
