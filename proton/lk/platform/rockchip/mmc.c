/*
 * Copyright (c) 2026 The Fuchsia Authors
 *
 * Use of this source code is governed by a MIT-style
 * license that can be found in the LICENSE file or at
 * https://opensource.org/licenses/MIT
 *
 * PIO SDHCI reader for RK3566 eMMC (dwcmshc @ fe310000).
 * SPL already brought the card up; we only issue CMD17/CMD18.
 */
#include <platform/mmc.h>

#include <lk/debug.h>
#include <lk/err.h>
#include <lk/reg.h>
#include <lk/trace.h>
#include <platform/rk3566.h>
#include <stdint.h>
#include <string.h>

#define LOCAL_TRACE 0

#define SDHCI_DMA_ADDRESS     0x00
#define SDHCI_BLOCK_SIZE      0x04
#define SDHCI_BLOCK_COUNT     0x06
#define SDHCI_ARGUMENT        0x08
#define SDHCI_TRANSFER_MODE   0x0c
#define SDHCI_COMMAND         0x0e
#define SDHCI_RESPONSE        0x10
#define SDHCI_BUFFER          0x20
#define SDHCI_PRESENT_STATE   0x24
#define SDHCI_INT_STATUS      0x30
#define SDHCI_INT_ENABLE      0x34
#define SDHCI_SIGNAL_ENABLE   0x38

#define SDHCI_CMD_INHIBIT     (1u << 0)
#define SDHCI_DATA_INHIBIT    (1u << 1)
#define SDHCI_CARD_PRESENT    (1u << 16)

#define SDHCI_TRNS_DMA        (1u << 0)
#define SDHCI_TRNS_BLK_CNT_EN (1u << 1)
#define SDHCI_TRNS_READ       (1u << 4)
#define SDHCI_TRNS_MULTI      (1u << 5)

#define SDHCI_INT_RESPONSE    (1u << 0)
#define SDHCI_INT_DATA_END    (1u << 1)
#define SDHCI_INT_DMA_END     (1u << 3)
#define SDHCI_INT_SPACE_AVAIL (1u << 4)
#define SDHCI_INT_DATA_AVAIL  (1u << 5)
#define SDHCI_INT_ERROR       (1u << 15)

#define SDHCI_CMD_RESP_NONE   0x00
#define SDHCI_CMD_RESP_LONG   0x01
#define SDHCI_CMD_RESP_SHORT  0x02
#define SDHCI_CMD_CRC         0x08
#define SDHCI_CMD_INDEX       0x10
#define SDHCI_CMD_DATA        0x20

#define CMD(idx, flags) ((uint16_t)(((idx) << 8) | (flags)))

#define SECTOR_SIZE     512
#define SPIN_LIMIT      2000000u
#define MMC_MAX_BLOCKS  128u /* 64 KiB; 16-bit BLOCK_COUNT and PIO FIFO */

static inline uint32_t sdhci_read32(uint32_t off) {
    return mmio_read32((volatile uint32_t *)(EMMC_BASE + off));
}

static inline uint16_t sdhci_read16(uint32_t off) {
    return mmio_read16((volatile uint16_t *)(EMMC_BASE + off));
}

static inline void sdhci_write32(uint32_t off, uint32_t val) {
    mmio_write32((volatile uint32_t *)(EMMC_BASE + off), val);
}

static inline void sdhci_write16(uint32_t off, uint16_t val) {
    mmio_write16((volatile uint16_t *)(EMMC_BASE + off), val);
}

static status_t wait_mask(uint32_t off, uint32_t mask, uint32_t want) {
    for (uint32_t i = 0; i < SPIN_LIMIT; i++) {
        if ((sdhci_read32(off) & mask) == want) {
            return NO_ERROR;
        }
    }
    return ERR_TIMED_OUT;
}

static status_t wait_int(uint32_t mask) {
    for (uint32_t i = 0; i < SPIN_LIMIT; i++) {
        uint32_t st = sdhci_read32(SDHCI_INT_STATUS);
        if (st & SDHCI_INT_ERROR) {
            sdhci_write32(SDHCI_INT_STATUS, st);
            return ERR_IO;
        }
        if (st & mask) {
            sdhci_write32(SDHCI_INT_STATUS, mask);
            return NO_ERROR;
        }
    }
    return ERR_TIMED_OUT;
}

static status_t send_cmd(uint16_t cmd, uint32_t arg) {
    status_t err;

    err = wait_mask(SDHCI_PRESENT_STATE, SDHCI_CMD_INHIBIT | SDHCI_DATA_INHIBIT, 0);
    if (err != NO_ERROR) {
        return err;
    }
    sdhci_write32(SDHCI_INT_STATUS, 0xffffffff);
    sdhci_write32(SDHCI_ARGUMENT, arg);
    sdhci_write16(SDHCI_COMMAND, cmd);
    return wait_int(SDHCI_INT_RESPONSE);
}

status_t rk_mmc_init(void) {
    uint32_t present = sdhci_read32(SDHCI_PRESENT_STATE);

    dprintf(INFO, "rk mmc: present 0x%x\n", present);
    if ((present & SDHCI_CARD_PRESENT) == 0) {
        return ERR_NOT_FOUND;
    }

    /* Mask irqs; PIO polls INT_STATUS. Keep the card in the state SPL left it. */
    sdhci_write32(SDHCI_SIGNAL_ENABLE, 0);
    sdhci_write32(SDHCI_INT_ENABLE, 0xffffffff);
    sdhci_write32(SDHCI_INT_STATUS, 0xffffffff);
    return NO_ERROR;
}

static status_t rk_mmc_read_once(uint32_t lba, uint8_t *out, size_t count) {
    status_t err;
    uint16_t mode;
    uint16_t cmd;

    err = wait_mask(SDHCI_PRESENT_STATE, SDHCI_CMD_INHIBIT | SDHCI_DATA_INHIBIT, 0);
    if (err != NO_ERROR) {
        return err;
    }

    sdhci_write32(SDHCI_INT_STATUS, 0xffffffff);
    sdhci_write16(SDHCI_BLOCK_SIZE, SECTOR_SIZE);
    sdhci_write16(SDHCI_BLOCK_COUNT, (uint16_t)count);
    sdhci_write32(SDHCI_ARGUMENT, lba);

    mode = SDHCI_TRNS_READ | SDHCI_TRNS_BLK_CNT_EN;
    cmd = CMD(17, SDHCI_CMD_RESP_SHORT | SDHCI_CMD_CRC | SDHCI_CMD_INDEX | SDHCI_CMD_DATA);
    if (count > 1) {
        mode |= SDHCI_TRNS_MULTI;
        cmd = CMD(18, SDHCI_CMD_RESP_SHORT | SDHCI_CMD_CRC | SDHCI_CMD_INDEX | SDHCI_CMD_DATA);
    }
    sdhci_write16(SDHCI_TRANSFER_MODE, mode);
    sdhci_write16(SDHCI_COMMAND, cmd);

    err = wait_int(SDHCI_INT_RESPONSE);
    if (err != NO_ERROR) {
        dprintf(CRITICAL, "rk mmc: cmd failed lba 0x%x count %zu\n", lba, count);
        return err;
    }

    for (size_t blk = 0; blk < count; blk++) {
        err = wait_int(SDHCI_INT_DATA_AVAIL);
        if (err != NO_ERROR) {
            dprintf(CRITICAL, "rk mmc: data timeout lba 0x%x blk %zu\n", lba, blk);
            return err;
        }
        for (size_t i = 0; i < SECTOR_SIZE; i += 4) {
            uint32_t w = sdhci_read32(SDHCI_BUFFER);
            memcpy(out + i, &w, 4);
        }
        out += SECTOR_SIZE;
    }

    if (count > 1) {
        (void)wait_int(SDHCI_INT_DATA_END);
        (void)send_cmd(CMD(12, SDHCI_CMD_RESP_SHORT | SDHCI_CMD_CRC | SDHCI_CMD_INDEX), 0);
    }
    return NO_ERROR;
}

status_t rk_mmc_read(uint32_t lba, void *dst, size_t count) {
    uint8_t *out = dst;

    if (!dst || count == 0) {
        return ERR_INVALID_ARGS;
    }

    while (count) {
        size_t n = count > MMC_MAX_BLOCKS ? MMC_MAX_BLOCKS : count;
        status_t err = rk_mmc_read_once(lba, out, n);
        if (err != NO_ERROR) {
            return err;
        }
        lba += (uint32_t)n;
        out += n * SECTOR_SIZE;
        count -= n;
    }
    return NO_ERROR;
}
