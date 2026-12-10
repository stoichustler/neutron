// Copyright 2026 The Fuchsia Authors
//
// Use of this source code is governed by a MIT-style
// license that can be found in the LICENSE file or at
// https://opensource.org/licenses/MIT
//
// RK3566 UART2 (snps,dw-apb-uart), same register layout as as370 DW8250.
// U-Boot already programmed 1.5 Mbps; only poke THR.

#include <stdint.h>

#include "debug.h"

#define UART_THR (0x0)
#define UART_LSR (0x14) /* TFA UARTLSR, 32-bit stride */
#define UART_LSR_THRE (1u << 5)
#define UART_LSR_TEMT (1u << 6)
#define UART_LSR_TXIDLE (UART_LSR_TEMT | UART_LSR_THRE)

#define UARTREG(reg) (*(volatile uint32_t*)(0xfe660000 + (reg)))

void uart_pputc(char c) {
  /* TFA console_16550_core_putc: wait TEMT|THRE, then TX. */
  while ((UARTREG(UART_LSR) & UART_LSR_TXIDLE) != UART_LSR_TXIDLE) {
  }
  UARTREG(UART_THR) = (uint32_t)(uint8_t)c;
}
