#pragma once

#include <platform/rk3566.h>

/*
 * GPT partition names. Override at build time, e.g.
 *   make lk platform=rk3566 LKBOOT_KERNEL_PART=boot
 * Defaults match boards/rk3566/parameter_gpt.txt.
 */
#ifndef LKBOOT_KERNEL_PART
#define LKBOOT_KERNEL_PART "kernel"
#endif
#ifndef LKBOOT_RAMDISK_PART
#define LKBOOT_RAMDISK_PART "ramdisk"
#endif
