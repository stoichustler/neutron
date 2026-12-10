// Copyright 2018 The Fuchsia Authors
//
// Use of this source code is governed by a MIT-style
// license that can be found in the LICENSE file or at
// https://opensource.org/licenses/MIT

#ifndef ZIRCON_KERNEL_TARGET_ARM64_BOOT_SHIM_DEBUG_H_
#define ZIRCON_KERNEL_TARGET_ARM64_BOOT_SHIM_DEBUG_H_

#include <stdint.h>

// RK3566 bring-up: print boot_shim: hi there! so a silent hang is not
// mistaken for "shim never ran".
#ifndef DEBUG_UART
#define DEBUG_UART 1
#endif

// Board specific.
void uart_pputc(char c);

// Always inline: an out-of-line helper used GOT/x18 and hung after uart_pputc.
static inline void uart_putc(char ch) { uart_pputc(ch); }

static inline void uart_puts(const char* str) {
  char ch;
  while ((ch = *str++)) {
    if (ch == '\n') {
      uart_pputc('\r');
    }
    uart_pputc(ch);
  }
}

static inline void uart_print_hex(uint64_t value) {
  const char digits[16] = {'0', '1', '2', '3', '4', '5', '6', '7',
                           '8', '9', 'a', 'b', 'c', 'd', 'e', 'f'};
  for (int i = 60; i >= 0; i -= 4) {
    uart_pputc(digits[(value >> i) & 0xf]);
  }
}

#endif  // ZIRCON_KERNEL_TARGET_ARM64_BOOT_SHIM_DEBUG_H_
