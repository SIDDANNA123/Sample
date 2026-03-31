/***************************************************************************/ /**
 * @file uart_example.h
 * @brief uart examples functions
 *******************************************************************************
 * # License
 * <b>Copyright 2023 Silicon Laboratories Inc. www.silabs.com</b>
 *******************************************************************************
 *
 * The licensor of this software is Silicon Laboratories Inc. Your use of this
 * software is governed by the terms of Silicon Labs Master Software License
 * Agreement (MSLA) available at
 * www.silabs.com/about-us/legal/master-software-license-agreement. This
 * software is distributed to you in Source Code format and is governed by the
 * sections of the MSLA applicable to Source Code.
 *
 ******************************************************************************/

#ifndef UART_EXAMPLE_H_
#define UART_EXAMPLE_H_

/*******************************************************************************
 *************************** Macros   *******************************
 ******************************************************************************/
// IF send and receive should happen continuously then both macros should be enabled
#define USE_SEND    DISABLE ///< Used to enable USART send
#define USE_RECEIVE ENABLE  ///< Used to enable USART receive
#include <stdbool.h>
#include <stdint.h>
/*******************************************************************************
 ********************************   ENUMS   ************************************
 ******************************************************************************/
//Enum for different transmission scenarios
typedef enum {
  SL_UART_SEND_DATA,
  SL_UART_RECEIVE_DATA,
  SL_UART_TRANSMISSION_COMPLETED,
} uart_mode_enum_t;
#include "sl_si91x_usart.h"   // 🔥 REQUIRED
// -----------------------------------------------------------------------------
// Prototypes
/***************************************************************************/ /**
 * UART example initialization function
 * 
 * @param none
 * @return none
 ******************************************************************************/
void uart_example_init(void);

/***************************************************************************/ /**
 * Function will run continuously and will wait for trigger
 * 
 * @param none
 * @return none
 ******************************************************************************/
void uart_example_process_action(void);

extern sl_usart_handle_t uart_handle;
extern uint8_t incomingData[100];

// //user defined
// // ================= HMI API =================
// void HMI_Init(void);
// void HMI_ShowIcon(uint16_t vp, uint16_t data);
// void HMI_OpenPage(uint16_t page);
// void HMI_ClearVar(uint16_t vp);
// void HMI_SendText(uint16_t vp, const char *text);

// // RX handling
// void HMI_ProcessRx(uint8_t *data, uint16_t length);

// // Application hooks (YOU implement)
// void HMI_OnStartPressed(void);
// void HMI_OnStopPressed(void);
// void HMI_OnPausePressed(void);
// void HMI_OnWifiSavePressed(void);
void delay_ms(uint32_t ms);

//user defined function prototypes
void Show_icon(uint16_t VpAddress, uint16_t Data);
void HMI_OpenPage(uint16_t VpAddress);
void clear_var(uint16_t VpAddress);
void Erase_text(uint16_t VpAddress);
void send_text(const uint8_t *text, uint16_t VpAddress);
void extract_ASCII_Data(uint8_t *Data, uint16_t VpAddress);
void uart_flush_rx(void);
int extract_var_data(uint16_t VpAddress);


#endif /* USART_EXAMPLE_H_ */
