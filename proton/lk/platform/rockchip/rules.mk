LOCAL_DIR := $(GET_LOCAL_DIR)

MODULE := $(LOCAL_DIR)

ARCH := arm64
ARM_CPU ?= cortex-a55
WITH_SMP ?= 0
LK_HEAP_IMPLEMENTATION ?= dlmalloc

MEMBASE := 0x00000000
MEMSIZE ?= 0x40000000
KERNEL_LOAD_OFFSET ?= 0x00a00000

RK3566_DTB := $(call TOBUILDDIR,$(LOCAL_DIR)/rk3566.dtb)

$(RK3566_DTB): $(LOCAL_DIR)/rk3566.dts
	@$(MKDIR)
	$(NOECHO)dtc -q -I dts -O dtb -o $@ $<

MODULE_SRCDEPS += $(RK3566_DTB)
MODULE_COMPILEFLAGS += -I$(dir $(RK3566_DTB))

MODULE_SRCS += \
    $(LOCAL_DIR)/debug.c \
    $(LOCAL_DIR)/mmc.c \
    $(LOCAL_DIR)/platform.c \
    $(LOCAL_DIR)/dtb.S

MODULE_DEPS += \
    dev/interrupt/arm_gic \
    dev/power/psci \
    dev/timer/arm_generic \
    dev/uart/dwc8250 \
    lib/cbuf \
    lib/fdtwalk

GLOBAL_DEFINES += \
    MEMBASE=$(MEMBASE) \
    MEMSIZE=$(MEMSIZE) \
    PLATFORM_SUPPORTS_PANIC_SHELL=1 \
    CONSOLE_HAS_INPUT_BUFFER=1 \
    TIMER_ARM_GENERIC_SELECTED=CNTV \
    MMU_WITH_TRAMPOLINE=1

ifeq ($(call TOBOOL,$(LK_BOOTLOADER)),true)
GLOBAL_DEFINES += LK_BOOTLOADER=1
endif

LINKER_SCRIPT += \
    $(BUILDDIR)/system-onesegment.ld

include make/module.mk
