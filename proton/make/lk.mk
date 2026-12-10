# LK (Little Kernel) BL33 / BL32. Images land in out/lk/<platform>/, not proton/lk/.
#
#   make lk
#   make lk platform=rk3566
#   make lk platform=qemu
#
# `platform=` is the user-facing knob. Do not pass PLATFORM= into lk/; that
# name is LK's SoC directory (qemu-virt-arm, rockchip).

LK_ROOT ?= $(ROOT)/proton/lk
LK_OUT_ROOT ?= $(ROOT)/out/lk

# `make lk platform=rk3566` and `make lk LK_PLATFORM=rk3566` both work.
# Ignore a leaked PLATFORM= from the command line for the inner LK build.
ifdef platform
LK_PLATFORM := $(platform)
endif
LK_PLATFORM ?= $(BOARD)
ifeq ($(LK_PLATFORM),qemu-arm64)
LK_PLATFORM := qemu
endif
ifeq ($(LK_PLATFORM),arm64)
LK_PLATFORM := qemu
endif
ifeq ($(LK_PLATFORM),)
LK_PLATFORM := qemu
endif

LK_PLATFORMS := qemu rk3566 rk3588

ifeq ($(LK_PLATFORM),qemu)
  LK_PROJECT_BOOT := qemu-virt-arm64-lkboot
  LK_PROJECT_TEE  := qemu-virt-arm64-trusty
else ifeq ($(LK_PLATFORM),rk3566)
  LK_PROJECT_BOOT := rk3566-lkboot
  LK_PROJECT_TEE  :=
else
  LK_PROJECT_BOOT :=
  LK_PROJECT_TEE  :=
endif

LK_OUT := $(LK_OUT_ROOT)/$(LK_PLATFORM)
TFA_ROOT := $(LK_ROOT)/tfa
TFA_OUT := $(LK_OUT)/tfa
RK_PREBUILT := $(ROOT)/prebuilt/rockchip

LK_TOOLCHAIN_PREFIX ?=
ifeq ($(LK_TOOLCHAIN_PREFIX),)
  ifneq ($(wildcard /home/beau/cc-toolchain/bin/aarch64-none-elf-gcc),)
    LK_TOOLCHAIN_PREFIX := /home/beau/cc-toolchain/bin/aarch64-none-elf-
  else
    LK_TOOLCHAIN_PREFIX := aarch64-none-elf-
  endif
endif

define lk-build-one
	$(MAKE) -C "$(LK_ROOT)" -j$(JOBS) $(1) \
	  MAKEOVERRIDES= \
	  TOOLCHAIN_PREFIX="$(LK_TOOLCHAIN_PREFIX)" \
	  BUILDROOT="$(LK_OUT)"
endef

define tfa-make
	$(MAKE) -C "$(TFA_ROOT)" -j$(JOBS) \
	  CROSS_COMPILE="$(LK_TOOLCHAIN_PREFIX)" \
	  BUILD_BASE="$(TFA_OUT)" \
	  $(1)
endef

.PHONY: lk
lk:
	@if ! echo " $(LK_PLATFORMS) " | grep -q " $(LK_PLATFORM) "; then \
	  echo "error: platform=$(LK_PLATFORM) is not a known LK platform."; \
	  echo "       allowed: $(LK_PLATFORMS)"; \
	  exit 1; \
	fi
	@if [ -z "$(LK_PROJECT_BOOT)" ]; then \
	  echo "error: LK project for platform=$(LK_PLATFORM) is not in tree yet."; \
	  exit 1; \
	fi
	@mkdir -p "$(LK_OUT)"
	@echo "==> lk $(LK_PROJECT_BOOT)  (out=$(LK_OUT))"
	@$(call lk-build-one,$(LK_PROJECT_BOOT))
	@cp -f "$(LK_OUT)/build-$(LK_PROJECT_BOOT)/lk.bin" "$(LK_OUT)/lk.bin"
	@cp -f "$(LK_OUT)/build-$(LK_PROJECT_BOOT)/lk.elf" "$(LK_OUT)/lk.elf"
	@if [ -n "$(LK_PROJECT_TEE)" ]; then \
	  echo "==> lk $(LK_PROJECT_TEE)  (out=$(LK_OUT))"; \
	  $(call lk-build-one,$(LK_PROJECT_TEE)); \
	  cp -f "$(LK_OUT)/build-$(LK_PROJECT_TEE)/lk.bin" "$(LK_OUT)/lk-tee.bin"; \
	  cp -f "$(LK_OUT)/build-$(LK_PROJECT_TEE)/lk.elf" "$(LK_OUT)/lk-tee.elf"; \
	fi
	@if [ "$(LK_PLATFORM)" = "qemu" ]; then \
	  echo "==> tfa PLAT=qemu  (BL32+BL33 -> lk.img)"; \
	  $(call tfa-make,PLAT=qemu ARCH=aarch64 DEBUG=0 SPD=trusty \
	    TRUSTY_SPD_WITH_GENERIC_SERVICES=1 NEED_BL32=yes \
	    ENABLE_SVE_FOR_NS=0 ENABLE_SME_FOR_NS=0 ENABLE_SME2_FOR_NS=0 \
	    QEMU_USE_GIC_DRIVER=QEMU_GICV3 ARM_LINUX_KERNEL_AS_BL33=1 \
	    BL32="$(LK_OUT)/lk-tee.bin" BL33="$(LK_OUT)/lk.bin" qemu_fw.bios); \
	  cp -f "$(TFA_OUT)/qemu/release/qemu_fw.bios" "$(LK_OUT)/lk.img"; \
	fi
	@if [ "$(LK_PLATFORM)" = "rk3566" ]; then \
	  echo "==> tfa PLAT=rk3568 bl31"; \
	  $(call tfa-make,PLAT=rk3568 ARCH=aarch64 DEBUG=0 bl31); \
	  echo "==> pack TFA+LK FIT  $(LK_OUT)/lk.img"; \
	  python3 "$(LK_ROOT)/scripts/pack-rk-fit.py" \
	    --bl31 "$(TFA_OUT)/rk3568/release/bl31/bl31.elf" \
	    "$(LK_OUT)/lk.bin" "$(LK_OUT)/lk.img"; \
	  cp -f "$(LK_OUT)/lk.img" "$(LK_OUT)/uboot.itb"; \
	fi
	@echo "==> lk images:"
	@ls -l "$(LK_OUT)/lk.bin" "$(LK_OUT)/lk.img" 2>/dev/null; \
	 if [ -n "$(LK_PROJECT_TEE)" ]; then ls -l "$(LK_OUT)/lk-tee.bin"; fi
