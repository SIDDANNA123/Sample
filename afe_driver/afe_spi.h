#ifndef AFE_SPI_H
#define AFE_SPI_H

#include "sl_si91x_ssi.h"
#include <stdint.h>

extern sl_ssi_handle_t g_ssi_handle;   /* filled by master init */

void spi_afe_init(sl_ssi_handle_t handle, uint8_t slave_number);

void writeToAFE(uint8_t afe_num, uint16_t reg_addr, uint32_t value);
uint32_t readFromAFE(uint8_t afe_num, uint16_t reg_addr);

#endif