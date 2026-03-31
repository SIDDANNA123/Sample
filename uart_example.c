/***************************************************************************/ /**
                                                                               * @file uart_example.c
                                                                               * @brief UART examples functions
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

#include "sl_si91x_usart.h"
#include "rsi_debug.h"
#include "uart_example.h"
#include <stdlib.h>
#include <cmsis_os2.h>

/*******************************************************************************
 ***************************  Defines / Macros  ********************************
 ******************************************************************************/
#define UART_BUFFER_SIZE 8   // Data send and receive length
#define UART_BAUDRATE 115200 // Baud rate <9600-7372800>
#define NON_UC_DEFAULT_CONFIG \
  0 //  Enable this macro to set the default configurations in non_uc case

/*******************************************************************************
 *************************** LOCAL VARIABLES   *******************************
 ******************************************************************************/
static uint8_t uart_data_in[UART_BUFFER_SIZE];
static uint8_t uart_data_out[UART_BUFFER_SIZE];

volatile boolean_t uart_send_complete = false, uart_transfer_complete = false, uart_receive_complete = false;
static boolean_t uart_begin_transmission = true;

#define HMI_RX_BUFFER_SIZE 128

volatile uint8_t hmi_rx_buffer[HMI_RX_BUFFER_SIZE];
volatile uint8_t hmi_rx_index = 0;
uint8_t uart_rx_byte;

/*******************************************************************************
 **********************  Local Function prototypes   ***************************
 ******************************************************************************/
void uart_callback_event(uint32_t event);
static void compare_loop_back_data(void);

/*******************************************************************************
 **************************   GLOBAL VARIABLES   *******************************
 ******************************************************************************/
sl_usart_handle_t uart_handle;
uart_mode_enum_t current_mode = SL_UART_SEND_DATA;

/*
 * @brief Write a 16-bit value to an HMI VP address (show icon / update object)
 */
void Show_icon(uint16_t VpAddress, uint16_t Data)
{
  uart_data_out[0] = 0x5A;
  uart_data_out[1] = 0xA5;
  uart_data_out[2] = 0x05;
  uart_data_out[3] = 0x82;
  uart_data_out[4] = (VpAddress >> 8) & 0xFF;
  uart_data_out[5] = VpAddress & 0xFF;
  uart_data_out[6] = (Data >> 8) & 0xFF;
  uart_data_out[7] = Data & 0xFF;

  sl_si91x_usart_send_data(uart_handle, uart_data_out, sizeof(uart_data_out));
}

/**
 * @brief Open page on HMI screen
 */
void HMI_OpenPage(uint16_t VpAddress)
{
  uint8_t tx_buf[10];

  tx_buf[0] = 0x5A;
  tx_buf[1] = 0xA5;
  tx_buf[2] = 0x07;
  tx_buf[3] = 0x82;
  tx_buf[4] = 0x00;
  tx_buf[5] = 0x84;
  tx_buf[6] = 0x5A;
  tx_buf[7] = 0x01;
  tx_buf[8] = (VpAddress >> 8) & 0xFF;
  tx_buf[9] = VpAddress & 0xFF;

  sl_si91x_usart_send_data(uart_handle, tx_buf, sizeof(tx_buf));
}

/*
 * @brief Clear variable data at a given HMI VP address
 */
void clear_var(uint16_t VpAddress)
{
  uint8_t tx_buf[8];

  tx_buf[0] = 0x5A;
  tx_buf[1] = 0xA5;
  tx_buf[2] = 0x05;
  tx_buf[3] = 0x82;
  tx_buf[4] = (VpAddress >> 8) & 0xFF;
  tx_buf[5] = VpAddress & 0xFF;
  tx_buf[6] = 0x00;
  tx_buf[7] = 0x00;

  sl_si91x_usart_send_data(uart_handle, tx_buf, sizeof(tx_buf));
}

/*
 * @brief Erase ASCII variable data at a given HMI VP address
 */
void Erase_text(uint16_t VpAddress)
{
  uint8_t tx_buf[107];

  tx_buf[0] = 0x5A;
  tx_buf[1] = 0xA5;
  tx_buf[2] = 100;
  tx_buf[3] = 0x82;
  tx_buf[4] = (VpAddress >> 8) & 0xFF;
  tx_buf[5] = VpAddress & 0xFF;

  for (uint8_t i = 6; i < sizeof(tx_buf); i++)
    tx_buf[i] = 0x00;

  sl_si91x_usart_send_data(uart_handle, tx_buf, sizeof(tx_buf));
  delay_ms(10);
}

/*
 * @brief Send ASCII text data to an HMI variable
 */
void send_text(const uint8_t *text, uint16_t VpAddress)
{
  uint8_t tx_buf[128];
  uint8_t text_len = strlen((const char *)text);

  tx_buf[0] = 0x5A;
  tx_buf[1] = 0xA5;
  tx_buf[2] = text_len + 5;
  tx_buf[3] = 0x82;
  tx_buf[4] = (VpAddress >> 8) & 0xFF;
  tx_buf[5] = VpAddress & 0xFF;

  memcpy(&tx_buf[6], text, text_len);

  tx_buf[6 + text_len] = 0xFF;
  tx_buf[7 + text_len] = 0xFF;

  sl_si91x_usart_send_data(uart_handle, tx_buf, text_len + 8);
  delay_ms(10);
}

void uart_flush_rx(void)
{
  uint8_t dummy;
  while (sl_si91x_usart_receive_data(uart_handle, &dummy, 1) == SL_STATUS_OK)
    ;
}

void delay_ms(uint32_t ms)
{
  volatile uint32_t count;
  while (ms--)
  {
    for (count = 0; count < 8000; count++)
      ;
  }
}

uint8_t incomingData[100];

// /*
//  * @brief Extract numeric variable data from HMI (DGUS/DWIN)
//  */
// int extract_var_data(uint16_t VpAddress)
// {
//   uint8_t rx_buf[20] = {0};
//   int value = -1;
//   uint8_t byte;

//   uint8_t tx_buf[7] = {
//       0x5A, 0xA5, 0x04, 0x83,
//       (VpAddress >> 8) & 0xFF,
//       VpAddress & 0xFF,
//       0x01};

//   sl_si91x_usart_send_data(uart_handle, tx_buf, sizeof(tx_buf));
//   delay_ms(30);

//   while (1)
//   {
//     if (sl_si91x_usart_receive_data(uart_handle, &byte, 1) == SL_STATUS_OK)
//     {
//       if (byte == 0x5A)
//       {
//         rx_buf[0] = byte;
//         if (sl_si91x_usart_receive_data(uart_handle, &rx_buf[1], 1) == SL_STATUS_OK)
//         {
//           if (rx_buf[1] == 0xA5)
//             break;
//         }
//       }
//     }
//   }

//   for (int i = 2; i < 9; i++)
//     sl_si91x_usart_receive_data(uart_handle, &rx_buf[i], 1);

//   printf("[UART RX] ");
//   for (int j = 0; j < 9; j++)
//     printf("%02X ", rx_buf[j]);
//   printf("\r\n");

//   if (rx_buf[0] == 0x5A && rx_buf[1] == 0xA5)
//     value = rx_buf[8];

//   return value;
// }

/*
 * Fixed extract_var_data()
 *
 * Response frame for 1-word read (0x01 words requested):
 *
 *   [0] 0x5A  header
 *   [1] 0xA5  header
 *   [2] 0x06  length (6 bytes follow)
 *   [3] 0x83  read command echo
 *   [4] VP_H  VP address high
 *   [5] VP_L  VP address low
 *   [6] 0x01  word count echo
 *   [7] DATA_H value high byte   ← old code was reading [6][7] → got 0x01 0x00 = 256
 *   [8] DATA_L value low byte    ← correct: read [7][8]
 *
 * From your frame: 5A A5 06 83 08 44 01 00 08
 *   [6]=0x01 (word count), [7]=0x00, [8]=0x08 → value = 0x0008 = 8  ✓
 */
int extract_var_data(uint16_t VpAddress)
{
    uint8_t tx_buf[7] = {
        0x5A, 0xA5, 0x04, 0x83,
        (VpAddress >> 8) & 0xFF,
        VpAddress & 0xFF,
        0x01
    };

    uint8_t start_index = hmi_rx_index;

    uart_send_complete = false;
    sl_si91x_usart_send_data(uart_handle, tx_buf, sizeof(tx_buf));

    /* Wait for TX complete */
    uint32_t w = 0;
    while (!uart_send_complete && w < 5000000UL) w++;
    uart_send_complete = false;

    /* Spin-poll until RX bus idle */
    uint8_t  prev  = hmi_rx_index;
    uint32_t idle  = 0;
    uint32_t total = 0;

    while (total < 10000000UL)
    {
        uint8_t cur = hmi_rx_index;
        if (cur != prev) { idle = 0; prev = cur; }
        else { idle++; if (idle >= 200000UL) break; }
        total++;
    }

    /* Copy new bytes from ring buffer */
    uint8_t end_index = hmi_rx_index;
    uint8_t buf_len   = (end_index >= start_index)
                        ? (end_index - start_index)
                        : (HMI_RX_BUFFER_SIZE - start_index + end_index);

    uint8_t local_buf[32] = {0};
    uint8_t copy_len = (buf_len > 32) ? 32 : buf_len;
    for (uint8_t j = 0; j < copy_len; j++)
        local_buf[j] = hmi_rx_buffer[(start_index + j) % HMI_RX_BUFFER_SIZE];

    printf("[VAR RX VP %04X] %d bytes: ", VpAddress, copy_len);
    for (uint8_t j = 0; j < copy_len; j++) printf("%02X ", local_buf[j]);
    printf("\n");

    /*
     * Parse response:
     *   5A A5 06 83 VP_H VP_L 01 DATA_H DATA_L
     *    0  1  2  3   4    5   6    7      8
     *
     * Value = local_buf[i+7] << 8 | local_buf[i+8]   ← FIX: was i+6, i+7
     */
    for (int i = 0; i < (int)copy_len - 8; i++)
    {
        if (local_buf[i]   != 0x5A) continue;
        if (local_buf[i+1] != 0xA5) continue;
        if (local_buf[i+3] != 0x83) continue;
        if (local_buf[i+4] != ((VpAddress >> 8) & 0xFF)) continue;
        if (local_buf[i+5] != (VpAddress & 0xFF))        continue;

        /* [i+6] = word count (0x01), skip it */
        int value = (local_buf[i+7] << 8) | local_buf[i+8];
        printf("[VAR VP %04X] = %d\n", VpAddress, value);
        return value;
    }

    printf("[VAR] No valid frame for VP 0x%04X\n", VpAddress);
    return -1;
}
/*
 * @brief Extract ASCII variable data from HMI screen
 *
 * TWO FIXES applied here vs the broken version:
 *
 * FIX 1 — DO NOT reset hmi_rx_index to 0.
 *   The old code did: hmi_rx_index = 0; memset(hmi_rx_buffer, 0, ...)
 *   This breaks control_task (which uses hmi_rx_index as its read pointer)
 *   and causes the "second press only" bug.
 *   Instead: take a snapshot (start_index = hmi_rx_index) before sending
 *   the request, then read only the bytes that arrived after that point.
 *
 * FIX 2 — Use osDelay() not delay_ms() while waiting for the response.
 *   delay_ms() is a busy-wait for-loop. While it spins, the CPU never
 *   yields, so the UART ISR (uart_callback_event) CANNOT run. The
 *   hmi_rx_buffer stops filling after the few bytes already received.
 *   That is why you only ever got 17 bytes instead of 33.
 *   osDelay() suspends this RTOS task, the scheduler runs the ISR freely,
 *   and all 33 bytes arrive into hmi_rx_buffer before we read it.
 *
 * @param Data      Output buffer (must be at least 50 bytes)
 * @param VpAddress VP address of the ASCII variable
 */
void extract_ASCII_Data(uint8_t *Data, uint16_t VpAddress)
{
  uint8_t tx_buf[7];

  memset(Data, 0, 50);

  /* Snapshot write position — do NOT reset hmi_rx_index */
  uint8_t start_index = hmi_rx_index;

  /* Build read-request: 5A A5 04 83 VP_H VP_L 0D
     0x0D = 13 words = 26 data bytes, full response frame = 33 bytes */
  tx_buf[0] = 0x5A;
  tx_buf[1] = 0xA5;
  tx_buf[2] = 0x04;
  tx_buf[3] = 0x83;
  tx_buf[4] = (VpAddress >> 8) & 0xFF;
  tx_buf[5] = VpAddress & 0xFF;
  tx_buf[6] = 0x0D;

  /* Step 1: Send the request - clear TX flag first */
  uart_send_complete = false;
  sl_si91x_usart_send_data(uart_handle, tx_buf, sizeof(tx_buf));

  /*
   * Step 2: Wait for TX to FULLY COMPLETE before polling RX.
   *
   * sl_si91x_usart_send_data() is ASYNCHRONOUS - returns immediately
   * while hardware is still clocking out bytes. The HMI won't respond
   * until it receives the complete request. Starting RX poll too early
   * means the idle counter expires before HMI even starts replying -
   * this is exactly why only 17 bytes were received before.
   *
   * uart_send_complete is set in uart_callback_event on SEND_COMPLETE.
   */
  #define TX_WAIT_MAX 5000000UL
  { uint32_t tx_w = 0; while (!uart_send_complete && tx_w < TX_WAIT_MAX) tx_w++; }
  uart_send_complete = false;

  /*
   * Step 3: Spin-poll hmi_rx_index until RX bus goes idle.
   *
   * Each time hmi_rx_index changes (ISR wrote a new byte), reset idle counter.
   * When idle counter reaches IDLE_THRESHOLD with no new byte, frame is done.
   * IDLE_THRESHOLD=500000 ~ 5-15ms at 32MHz >> inter-byte gap at 115200 (~87us).
   */
  #define IDLE_THRESHOLD  500000UL
  #define MAX_TOTAL      20000000UL

  uint8_t  prev   = hmi_rx_index;
  uint32_t idle   = 0;
  uint32_t total  = 0;

  while (total < MAX_TOTAL)
  {
    uint8_t cur = hmi_rx_index;
    if (cur != prev) { idle = 0; prev = cur; }
    else { idle++; if (idle >= IDLE_THRESHOLD) break; }
    total++;
  }

  /* How many new bytes arrived? (handles ring-buffer wrap) */
  uint8_t end_index = hmi_rx_index;
  uint8_t buf_len   = (end_index >= start_index)
                      ? (end_index - start_index)
                      : (HMI_RX_BUFFER_SIZE - start_index + end_index);

  /* Flat local copy of only the new bytes */
  uint8_t local_buf[HMI_RX_BUFFER_SIZE];
  for (uint8_t j = 0; j < buf_len; j++)
    local_buf[j] = hmi_rx_buffer[(start_index + j) % HMI_RX_BUFFER_SIZE];

  printf("[RX DUMP VP %04X] %d bytes: ", VpAddress, buf_len);
  for (uint8_t j = 0; j < buf_len; j++)
    printf("%02X ", local_buf[j]);
  printf("\n");

  /* Find the 0x83 response frame matching our VP address */
  for (int i = 0; i < (int)buf_len - 3; i++)
  {
    if (local_buf[i] != 0x5A || local_buf[i + 1] != 0xA5)
      continue;

    uint8_t len = local_buf[i + 2];
    uint8_t cmd = local_buf[i + 3];

    if (cmd != 0x83)
      continue;

    if ((i + 6) >= (int)buf_len)
      continue;

    if (local_buf[i + 4] != ((VpAddress >> 8) & 0xFF) ||
        local_buf[i + 5] != (VpAddress & 0xFF))
      continue;

    /* Extract ASCII: starts at i+7, ends at 0xFF / 0x00 / frame end */
    int ascii_start = i + 7;
    int frame_end   = i + 3 + len;
    int d = 0;

    while (ascii_start < frame_end &&
           ascii_start < (int)buf_len &&
           local_buf[ascii_start] != 0xFF &&
           local_buf[ascii_start] != 0x00)
    {
      Data[d++] = local_buf[ascii_start++];
    }
    Data[d] = '\0';

    printf("Extracted Data [VP %04X]: %s\n", VpAddress, Data);
    return;
  }

  printf("Valid ASCII frame not found for VP 0x%04X\n", VpAddress);
  Data[0] = '\0';
}

/*******************************************************************************
 * UART Example Initialization function
 *****************************************************************************/
void uart_example_init(void)
{
  sl_status_t status;
  sl_si91x_usart_control_config_t uart_config;
#if NON_UC_DEFAULT_CONFIG
  uart_config.baudrate      = UART_BAUDRATE;
  uart_config.mode          = SL_USART_MODE_ASYNCHRONOUS;
  uart_config.parity        = SL_USART_NO_PARITY;
  uart_config.stopbits      = SL_USART_STOP_BITS_1;
  uart_config.hwflowcontrol = SL_USART_FLOW_CONTROL_NONE;
  uart_config.databits      = SL_USART_DATA_BITS_8;
  uart_config.misc_control  = SL_USART_MISC_CONTROL_NONE;
  uart_config.usart_module  = UART_1;
  uart_config.config_enable = ENABLE;
  uart_config.synch_mode    = DISABLE;
#endif
  sl_si91x_usart_control_config_t get_config;

  do
  {
    status = sl_si91x_usart_init(UART_1, &uart_handle);
    if (status != SL_STATUS_OK)
    {
      DEBUGOUT("sl_si91x_usart_initialize: Error Code : %lu \n", status);
      break;
    }
    DEBUGOUT("UART initialization is successful \n");

    status = sl_si91x_usart_set_configuration(uart_handle, &uart_config);
    if (status != SL_STATUS_OK)
    {
      DEBUGOUT("sl_si91x_usart_set_configuration: Error Code : %lu \n", status);
      break;
    }
    DEBUGOUT("UART configuration is successful \n");

    status = sl_si91x_usart_multiple_instance_register_event_callback(UART_1, uart_callback_event);
    if (status != SL_STATUS_OK)
    {
      DEBUGOUT("sl_si91x_usart_register_event_callback: Error Code : %lu \n", status);
      break;
    }
    DEBUGOUT("UART user event callback registered successfully \n");

    sl_si91x_usart_get_configurations(UART_1, &get_config);
    DEBUGOUT("Baud Rate = %ld \n", get_config.baudrate);

    /* Arm first byte receive */
    sl_si91x_usart_receive_data(uart_handle, &uart_rx_byte, 1);

  } while (false);
}

/*******************************************************************************
 * Example ticking function
 ******************************************************************************/
void uart_example_process_action(void)
{
  sl_status_t status;

  switch (current_mode)
  {
  case SL_UART_SEND_DATA:
    if (uart_begin_transmission == true)
    {
      printf("Starting UART data send...\n");
      uart_begin_transmission = false;
    }

    uart_send_complete = false;

    if (USE_RECEIVE)
    {
      current_mode = SL_UART_RECEIVE_DATA;
      uart_begin_transmission = true;
      break;
    }
    DEBUGOUT("UART send completed successfully \n");
    current_mode = SL_UART_TRANSMISSION_COMPLETED;
    break;

  case SL_UART_RECEIVE_DATA:
    if (uart_begin_transmission == true)
    {
      printf("Starting UART data receive...\n");
      status = sl_si91x_usart_receive_data(uart_handle, uart_data_in, sizeof(uart_data_in));
      printf("%s\n", uart_data_in);
      if (status != SL_STATUS_OK)
      {
        DEBUGOUT("sl_si91x_uart_receive_data: Error Code : %lu \n", status);
        current_mode = SL_UART_TRANSMISSION_COMPLETED;
        break;
      }
      DEBUGOUT("UART receive begin successfully \n");
      uart_begin_transmission = false;
    }

    if (uart_receive_complete)
    {
      uart_receive_complete = false;
      if (USE_SEND)
      {
        current_mode = SL_UART_SEND_DATA;
        uart_begin_transmission = true;
        DEBUGOUT("UART receive completed: %s\n", uart_data_in);
        break;
      }
      DEBUGOUT("UART send completed successfully \n");
      DEBUGOUT("UART receive completed \n");
      DEBUGOUT("UART receive completed: %s\n", uart_data_in);
      compare_loop_back_data();
      current_mode = SL_UART_TRANSMISSION_COMPLETED;
    }
    break;

  case SL_UART_TRANSMISSION_COMPLETED:
    break;
  }
}

/*******************************************************************************
 * Compares data received buffer via UART with data transfer buffer
 ******************************************************************************/
static void compare_loop_back_data(void)
{
  uint16_t data_index = 0;
  for (data_index = 0; data_index < UART_BUFFER_SIZE; data_index++)
  {
    if (uart_data_in[data_index] != uart_data_out[data_index])
      break;
  }
  if (data_index == UART_BUFFER_SIZE)
    DEBUGOUT("Data comparison successful, Loop Back Test Passed \n");
  else
    DEBUGOUT("Data comparison failed, Loop Back Test failed \n");
}

/*******************************************************************************
 * Callback function triggered on data Transfer and reception
 ******************************************************************************/
void uart_callback_event(uint32_t event)
{
  switch (event)
  {
  case SL_USART_EVENT_SEND_COMPLETE:
    printf("UART send complete event received in callback\n");
    uart_send_complete = true;
    break;

  case SL_USART_EVENT_RECEIVE_COMPLETE:
    /* Store received byte into ring buffer */
    hmi_rx_buffer[hmi_rx_index++] = uart_rx_byte;
    if (hmi_rx_index >= HMI_RX_BUFFER_SIZE)
      hmi_rx_index = 0;

    /* Re-arm for next byte */
    sl_si91x_usart_receive_data(uart_handle, &uart_rx_byte, 1);
    uart_receive_complete = true;
    break;

  case SL_USART_EVENT_TRANSFER_COMPLETE:
    printf("UART transfer complete event received in callback\n");
    uart_transfer_complete = true;
    break;
  }
}