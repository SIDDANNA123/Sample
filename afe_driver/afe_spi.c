#include "afe_spi.h"
#include "sl_si91x_ssi.h"
#include "stdio.h"

#define AFE_SPI_DEBUG 1

#if AFE_SPI_DEBUG
static void afe_spi_log_frame(const char *op,
                              uint8_t afe_num,
                              uint16_t reg_addr,
                              const uint8_t *tx,
                              const uint8_t *rx,
                              sl_status_t status)
{
    printf("AFE_SPI %s AFE%u REG=0x%03X STATUS=%lu TX=[%02X %02X %02X %02X %02X] RX=[%02X %02X %02X %02X %02X]\n",
           op,
           (unsigned int)afe_num,
           (unsigned int)reg_addr,
           (unsigned long)status,
           tx[0],
           tx[1],
           tx[2],
           tx[3],
           tx[4],
           rx[0],
           rx[1],
           rx[2],
           rx[3],
           rx[4]);
}
#endif

/* slave number used for both AFEs; change if each chip has a separate
   CS pin or if you toggle a GPIO yourself. */
static uint8_t g_afe_slave = SSI_SLAVE_0;
sl_ssi_handle_t g_ssi_handle = NULL;

void spi_afe_init(sl_ssi_handle_t handle, uint8_t slave_number)
{
    printf("Initializing SPI for AFE communication\n");
    g_ssi_handle = handle;
    g_afe_slave = slave_number;
}

static void afe_select(uint8_t afe_num)
{
    /* if your board has two AFEs on the same bus, change this routine
       to assert the appropriate GPIO or call sl_si91x_ssi_set_slave_number */
    sl_si91x_ssi_set_slave_number(afe_num == 1 ? SSI_SLAVE_0 : SSI_SLAVE_1);
}

void writeToAFE(uint8_t afe_num, uint16_t reg_addr, uint32_t value)
{
    uint8_t tx[5];
    uint8_t rx[5] = {0};
    sl_status_t status;

    afe_select(afe_num);

    /* example 3‑byte write: first byte = address | write‑bit = 0 */
    tx[0] = (uint8_t)(reg_addr >> 8);
    tx[1] = (uint8_t)reg_addr;
    tx[2] = (uint8_t)(value >> 16);
    tx[3] = (uint8_t)(value >> 8);
    tx[4] = (uint8_t)value;

    status = sl_si91x_ssi_transfer_data(g_ssi_handle, tx, rx, sizeof(tx));
#if AFE_SPI_DEBUG
    afe_spi_log_frame("WR", afe_num, reg_addr, tx, rx, status);
#endif
}

uint32_t readFromAFE(uint8_t afe_num, uint16_t reg_addr)
{
    uint8_t tx[5] = {0};
    uint8_t rx[5] = {0};
    uint32_t result;
    sl_status_t status;

    afe_select(afe_num);

    /* example 3‑byte read: set MSB of first byte */
    tx[0] = 0x80 | (uint8_t)(reg_addr >> 8);
    tx[1] = (uint8_t)reg_addr;

    status = sl_si91x_ssi_transfer_data(g_ssi_handle, tx, rx, sizeof(tx));
#if AFE_SPI_DEBUG
    afe_spi_log_frame("RD", afe_num, reg_addr, tx, rx, status);
#endif

    result = ((uint32_t)rx[2] << 16) | ((uint32_t)rx[3] << 8) | rx[4];
    printf("Read 0x%06X from AFE%u REG=0x%03X\n", (unsigned int)result, afe_num, (unsigned int)reg_addr);
    return result;
}
