/***************************************************************************/ /**
* @file  ssi_master_example.c
* @brief SSI Master example.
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
// Include Files

#include "sl_si91x_ssi.h"
#include "rsi_debug.h"
#include "rsi_rom_clks.h"
#include "ssi_master.h"
#include "sl_ulp_timer_instances.h"
#include "sl_si91x_ulp_timer_common_config.h"

#include "rsi_rom_clks.h"
#include "afe_spi.h"
#include "AFE_functions.h"
#include "AFE_toplevel_functions.h"

/*******************************************************************************
 ***************************  Defines / Macros  ********************************
 ******************************************************************************/
#define SSI_MASTER_BUFFER_SIZE             2    // Length of data to be sent through SPI
#define SSI_MASTER_DIVISION_FACTOR         0         // Division Factor
#define SSI_MASTER_INTF_PLL_CLK            180000000 // PLL Clock frequency
#define SSI_MASTER_INTF_PLL_REF_CLK        40000000  // PLL Ref Clock frequency
#define SSI_MASTER_SOC_PLL_CLK             20000000  // SOC PLL Clock frequency
#define SSI_MASTER_SOC_PLL_REF_CLK         40000000  // SOC PLL REFERENCE CLOCK frequency
#define SSI_MASTER_INTF_PLL_500_CTRL_VALUE 0xD900    // Interface PLL control value
#define SSI_MASTER_SOC_PLL_MM_COUNT_LIMIT  0xA4      // SOC PLL count limit
#define SSI_MASTER_BIT_WIDTH               8         // SSI bit width
#define SSI_MASTER_BAUDRATE                400000  // SSI baudrate
#define SSI_MASTER_MAX_BIT_WIDTH           16        // Maximum Bit width
#define SSI_MASTER_RECEIVE_SAMPLE_DELAY    0         // By default sample delay is 0
#define TIMER_FREQUENCY                    32000     // Timer frequency for delay
#define INITIAL_COUNT                      7000      // Count configured at timer init
#define SYNC_TIME                          5000      // Delay to sync master and slave
#define RECEIVE_SYNC_TIME                  500       // Delay to settle the slave after send
#define SELF_TEST_TRANSFER_TIMEOUT_MS      200
/*******************************************************************************
 **********************  Local Function prototypes   ***************************
 ******************************************************************************/
static sl_status_t ssi_master_init_clock_configuration_structure(sl_ssi_clock_config_t *clock_config);
static void ssi_master_callback_event_handler(uint32_t event);
static void ssi_master_compare_loopback_data(void);
static void init_timer_for_sync(void);
static void wait_for_sync(uint16_t time_ms);
static uint32_t get_field_value(uint32_t reg_val, uint8_t msb, uint8_t lsb);
static void emg_stream_poll(void);
static boolean_t ssi_transfer_wait_complete(uint16_t timeout_ms);
static boolean_t ssi_run_loopback_pattern_test(void);
static boolean_t ssi_run_no_slave_self_test(void);

/*******************************************************************************
 **********************  Local variables   *************************************
 ******************************************************************************/
static uint8_t ssi_master_tx_buffer[SSI_MASTER_BUFFER_SIZE] = { '\0' };
static uint8_t ssi_master_rx_buffer[SSI_MASTER_BUFFER_SIZE] = { '\0' };
static sl_ssi_handle_t ssi_driver_handle                    = NULL;
static boolean_t ssi_master_transfer_complete               = false;
static uint16_t size_factor                                 = 1;
static uint32_t ssi_slave_number                            = SSI_SLAVE_0;
static uint32_t emg_sample_count                            = 0;

/// @brief Enumeration for different transmission scenarios
typedef enum {
  SSI_MASTER_EMG_STREAM,
  SSI_MASTER_TRANSFER_DATA,
  SSI_MASTER_RECEIVE_DATA,
  SSI_MASTER_SEND_DATA,
  SSI_MASTER_TRANSMISSION_COMPLETED,
} ssi_mode_enum_t;
static ssi_mode_enum_t ssi_master_current_mode = SSI_MASTER_TRANSFER_DATA;

/*******************************************************************************
 **************************   GLOBAL FUNCTIONS   *******************************
 ******************************************************************************/
/*******************************************************************************
 * @fn         ssi_master_example_init()
 * @brief      Main Application Function
 * @return     None
 ******************************************************************************/
void ssi_master_init(void)
{
  // uint16_t i            = 0;
  sl_status_t sl_status = 0;
  sl_ssi_clock_config_t ssi_clock_config;
  sl_ssi_version_t ssi_version;
  // Configuring the user configuration structure
  sl_ssi_control_config_t ssi_master_config;
  ssi_master_config.bit_width            = SSI_MASTER_BIT_WIDTH;
  ssi_master_config.device_mode          = SL_SSI_MASTER_ACTIVE;
  ssi_master_config.clock_mode           = SL_SSI_PERIPHERAL_CPOL0_CPHA0;
  ssi_master_config.baud_rate            = SSI_MASTER_BAUDRATE;
  ssi_master_config.receive_sample_delay = SSI_MASTER_RECEIVE_SAMPLE_DELAY;

  // // Filled data into input buffer
  // for (i = 0; i < SSI_MASTER_BUFFER_SIZE; i++) {
  //   ssi_master_tx_buffer[i] = (uint8_t)(i + 1);
  // }

  //User Defined data
  ssi_master_tx_buffer[0] = 0xAA;  // 10101010
  ssi_master_tx_buffer[1] = 0x55;  // 01010101

  do {
    // Initialzing the timer
    init_timer_for_sync();
    // Version information of SSI driver
    ssi_version = sl_si91x_ssi_get_version();
    DEBUGOUT("SSI version is fetched successfully \n");
    DEBUGOUT("API version is %d.%d.%d\n", ssi_version.release, ssi_version.major, ssi_version.minor);
    // Clock Config for the SSI driver
    sl_status = ssi_master_init_clock_configuration_structure(&ssi_clock_config);
    if (sl_status != SL_STATUS_OK) {
      DEBUGOUT("SSI Clock get Configuration Failed, Error Code : %lu \n", sl_status);
      break;
    }
    DEBUGOUT("SSI Clock get Configuration Success\n");
    sl_status = sl_si91x_ssi_configure_clock(&ssi_clock_config);
    if (sl_status != SL_STATUS_OK) {
      DEBUGOUT("SSI Clock Configuration Failed, Error Code : %lu \n", sl_status);
      break;
    }
    DEBUGOUT("SSI Clock Configuration Success \n");
    // Initialize the SSI driver
    sl_status = sl_si91x_ssi_init(ssi_master_config.device_mode, &ssi_driver_handle);
    if (sl_status != SL_STATUS_OK) {
      DEBUGOUT("SSI Initialization Failed, Error Code : %lu \n", sl_status);
      break;
    }
    DEBUGOUT("SSI Initialization Success \n");

    // Configure the SSI to Master, 16-bit mode @10000 kBits/sec
    sl_status = sl_si91x_ssi_set_configuration(ssi_driver_handle, &ssi_master_config, ssi_slave_number);
    if (sl_status != SL_STATUS_OK) {
      DEBUGOUT("Failed to Set Configuration Parameters to SSI, Error Code : %lu \n", sl_status);
      break;
    }
    DEBUGOUT("Set Configuration Parameters to SSI \n");
    // Register the user callback
    sl_status = sl_si91x_ssi_register_event_callback(ssi_driver_handle, ssi_master_callback_event_handler);
    if (sl_status != SL_STATUS_OK) {
      DEBUGOUT("SSI register event callback Failed, Error Code : %lu \n", sl_status);
      break;
    }
    DEBUGOUT("SSI register event callback Success \n");
    // Fetching and printing the current clock division factor
    DEBUGOUT("Current Clock division factor is %lu \n", sl_si91x_ssi_get_clock_division_factor(ssi_driver_handle));
    // Fetching and printing the current frame length
    DEBUGOUT("Current Frame Length is %lu \n", sl_si91x_ssi_get_frame_length(ssi_driver_handle));
    if (sl_si91x_ssi_get_frame_length(ssi_driver_handle) >= SSI_MASTER_BIT_WIDTH) {
      size_factor = sizeof(ssi_master_tx_buffer[0]);
    }

    //user defined function calls
    /* tell the AFE driver about the handle */
    spi_afe_init(ssi_driver_handle, SSI_SLAVE_0);
    /* build the in-memory register map and run AFE EMG power-up sequence */
    afe_config_regmap();
    configure_3Lead_EMG_system();
    readFromAFE(1,195);  // USER DEFINED example read from AFE register for validation
#if NO_SLAVE_SELF_TEST
    (void)ssi_run_no_slave_self_test();
#endif

    // Syncing window after AFE startup
    wait_for_sync(SYNC_TIME);
    // Enter EMG streaming mode.
    ssi_master_current_mode = SSI_MASTER_EMG_STREAM;

  } while (false);
}
/*******************************************************************************
 * Implementation of state machine for Transfer data, receive data and
 * send data.
 ******************************************************************************/
void ssi_master_example_process_action(void)
{
  static sl_status_t status;
  static boolean_t ssi_master_begin_transmission = true;
  // In this switch case, according to the macros enabled in header file, it starts to execute the APIs
  // Assuming all the macros are enabled, after transfer, receive will be executed and after receive
  // send will be executed.
  switch (ssi_master_current_mode) {
    case SSI_MASTER_EMG_STREAM:
      emg_stream_poll();
      break;
    case SSI_MASTER_TRANSFER_DATA:
      if (ssi_master_begin_transmission == true) {
        // Validation for executing the API only once
        sl_si91x_ssi_set_slave_number((uint8_t)ssi_slave_number);
        status = sl_si91x_ssi_transfer_data(ssi_driver_handle,
                                            ssi_master_tx_buffer,
                                            ssi_master_rx_buffer,
                                            sizeof(ssi_master_tx_buffer) / size_factor);
        if (status != SL_STATUS_OK) {
          // If it fails to execute the API, it will not execute rest of the things
          DEBUGOUT("sl_si91x_ssi_transfer_data: Error Code : %lu \n", status);
          ssi_master_current_mode = SSI_MASTER_TRANSMISSION_COMPLETED;
          break;
        }
        DEBUGOUT("SSI transfer begin successfully \n");
        ssi_master_begin_transmission = false;
      }
      if (ssi_master_transfer_complete) {
        ssi_master_transfer_complete = false;
        DEBUGOUT("SSI transfer completed successfully \n");
        // After comparing the loopback transfer, it compares the data_out and
        // data_in.

        for(int i=0; i<2; i++)
        {
          DEBUGOUT(" Transmitted Data: 0x%02X , Received Data: 0x%02X \n",ssi_master_tx_buffer[i],ssi_master_rx_buffer[i]);
        }
        ssi_master_compare_loopback_data();
        if (SSI_MASTER_SEND) {
          // If send macro is enabled, current mode is set to send
          ssi_master_current_mode       = SSI_MASTER_SEND_DATA;
          ssi_master_begin_transmission = true;
          break;
        }
        if (SSI_MASTER_RECEIVE) {
          // If receive macro is enabled, current mode is set to receive
          ssi_master_current_mode       = SSI_MASTER_RECEIVE_DATA;
          ssi_master_begin_transmission = true;
          break;
        }
        // If above macros are not enabled, current mode is set to complete
        ssi_master_current_mode = SSI_MASTER_TRANSMISSION_COMPLETED;
      }
      break;
    case SSI_MASTER_SEND_DATA:
      if (ssi_master_begin_transmission) {
        // Validation for executing the API only once
        sl_si91x_ssi_set_slave_number((uint8_t)ssi_slave_number);
        status =
          sl_si91x_ssi_send_data(ssi_driver_handle, ssi_master_tx_buffer, sizeof(ssi_master_tx_buffer) / size_factor);
        if (status != SL_STATUS_OK) {
          // If it fails to execute the API, it will not execute rest of the things
          DEBUGOUT("sl_si91x_ssi_send_data: Error Code : %lu \n", status);
          ssi_master_current_mode = SSI_MASTER_TRANSMISSION_COMPLETED;
          break;
        }
        DEBUGOUT("SSI send begin successfully \n");
        ssi_master_begin_transmission = false;
      }
      //Waiting till the send is completed
      if (ssi_master_transfer_complete) {
        // If DMA is enabled, it will wait until transfer_complete flag is set.
        ssi_master_transfer_complete = false;
        if (SSI_MASTER_RECEIVE) {
          // If receive macro is enabled, current mode is set to send
          ssi_master_current_mode       = SSI_MASTER_RECEIVE_DATA;
          ssi_master_begin_transmission = true;
          DEBUGOUT("SSI send completed \n");
          break;
        }
        DEBUGOUT("SSI send completed \n");
         for(int i=0; i<2; i++)
        {
          DEBUGOUT(" Transmitted Data: 0x%02X , Received Data: 0x%02X \n",ssi_master_tx_buffer[i],ssi_master_rx_buffer[i]);
        }
        // If receive macro is not enabled, current mode is set to completed.
        ssi_master_current_mode = SSI_MASTER_TRANSMISSION_COMPLETED;
      }
      break;
    case SSI_MASTER_RECEIVE_DATA:
      if (ssi_master_begin_transmission == true) {
        wait_for_sync(RECEIVE_SYNC_TIME);
        // Validation for executing the API only once
        sl_si91x_ssi_set_slave_number((uint8_t)ssi_slave_number);
        status = sl_si91x_ssi_receive_data(ssi_driver_handle,
                                           ssi_master_rx_buffer,
                                           sizeof(ssi_master_rx_buffer) / size_factor);
        if (status != SL_STATUS_OK) {
          // If it fails to execute the API, it will not execute rest of the things
          DEBUGOUT("sl_si91x_ssi_receive_data: Error Code : %lu \n", status);
          ssi_master_current_mode = SSI_MASTER_TRANSMISSION_COMPLETED;
          break;
        }
        DEBUGOUT("SSI receive begin successfully \n");
        ssi_master_begin_transmission = false;
        //Waiting till the receive is completed
      }
      if (ssi_master_transfer_complete) {
        // If DMA is enabled, it will wait until transfer_complete flag is set.
        ssi_master_transfer_complete = false;
        DEBUGOUT("SSI receive completed \n");
        ssi_master_compare_loopback_data();
        // At last, current mode is set to completed
        ssi_master_current_mode = SSI_MASTER_TRANSMISSION_COMPLETED;
      }
      break;
    case SSI_MASTER_TRANSMISSION_COMPLETED:
      break;
  }
}

/*******************************************************************************
 * @fn         ssi_master_compare_loopback_data()
 * @brief      Internal private Function which validates input and output buffers
 *             and decides whether the test case passed/failed.
 * @return     None
*******************************************************************************/
static void ssi_master_compare_loopback_data(void)
{
  // If the data width is not standard (8-bit) then the data should be masked.
  // The extra bits of the integer should be always zero.
  // For example, if bit width is 7, then from 8-15 all bits should be zero in a 16 bit integer.
  // So mask has value according to the data width and it is applied to the data.
  uint16_t ssi_data_index;
  uint32_t ssi_frame_length = 0;
  uint16_t ssi_mask         = (uint16_t)~0;
  ssi_frame_length          = sl_si91x_ssi_get_frame_length(ssi_driver_handle);
  ssi_mask                  = ssi_mask >> (SSI_MASTER_MAX_BIT_WIDTH - ssi_frame_length);
  for (ssi_data_index = 0; ssi_data_index < SSI_MASTER_BUFFER_SIZE; ssi_data_index++) {
    ssi_master_rx_buffer[ssi_data_index] &= (uint8_t)ssi_mask;
    ssi_master_tx_buffer[ssi_data_index] &= (uint8_t)ssi_mask;
    if (ssi_master_tx_buffer[ssi_data_index] != ssi_master_rx_buffer[ssi_data_index]) {
      break;
    }
  }
  if (ssi_data_index == SSI_MASTER_BUFFER_SIZE) {
    DEBUGOUT("Data comparison successful, Loop Back Test Passed \n");
  } else {
    DEBUGOUT("Data comparison failed, Loop Back Test failed \n");
  }
}

/*******************************************************************************
 * To set the values in the SSI Master clock config structure
 *
 * @param[in] clock config structure
 * @return    SL_STATUS_OK if set was fine, SL_STATUS_NULL_POINTER if NULL ptr
 *            passed in.
 * *
*******************************************************************************/
static sl_status_t ssi_master_init_clock_configuration_structure(sl_ssi_clock_config_t *clock_config)
{
  if (clock_config == NULL) {
    return SL_STATUS_NULL_POINTER;
  }

  clock_config->soc_pll_mm_count_value     = SSI_MASTER_SOC_PLL_MM_COUNT_LIMIT;
  clock_config->intf_pll_500_control_value = SSI_MASTER_INTF_PLL_500_CTRL_VALUE;
  clock_config->intf_pll_clock             = SSI_MASTER_INTF_PLL_CLK;
  clock_config->intf_pll_reference_clock   = SSI_MASTER_INTF_PLL_REF_CLK;
  clock_config->soc_pll_clock              = SSI_MASTER_SOC_PLL_CLK;
  clock_config->soc_pll_reference_clock    = SSI_MASTER_SOC_PLL_REF_CLK;
  clock_config->division_factor            = SSI_MASTER_DIVISION_FACTOR;
  return SL_STATUS_OK;
}

/*******************************************************************************
 * @brief  SSI Master callback handler
 * @param[in]event SSI Master transmit and receive events
 * @return   None
*******************************************************************************/
static void ssi_master_callback_event_handler(uint32_t event)
{
  switch (event) {
    case SSI_EVENT_TRANSFER_COMPLETE:
      ssi_master_transfer_complete = true;
      break;

    case SSI_EVENT_DATA_LOST:
      // Occurs in slave mode when data is requested/sent by master
      // but send/receive/transfer operation has not been started
      // and indicates that data is lost. Occurs also in master mode
      // when driver cannot transfer data fast enough.
      break;

    case SSI_EVENT_MODE_FAULT:
      // Occurs in master mode when Slave Select is deactivated and
      // indicates Master Mode Fault.
      break;
  }
}

/*******************************************************************************
 * @brief  Initialization of timer for sync
 * @param[in] None
 * @return   None
*******************************************************************************/
static void init_timer_for_sync(void)
{
  sl_status_t status;
  status = sl_si91x_ulp_timer_configure_clock(&sl_timer_clk_handle);
  if (status != SL_STATUS_OK) {
    DEBUGOUT("sl_si91x_ulp_timer_configure_clock failed, error code: %ld", status);
  }
  status = sl_si91x_ulp_timer_set_configuration(&sl_timer_handle_timer0);
  if (status != SL_STATUS_OK) {
    DEBUGOUT("sl_si91x_ulp_timer_set_configuration failed, error code: %ld", status);
  }
  status = sl_si91x_ulp_timer_set_count(TIMER_0, TIMER_FREQUENCY * INITIAL_COUNT);
  if (status != SL_STATUS_OK) {
    DEBUGOUT("sl_si91x_ulp_timer_set_count failed, error code: %ld", status);
  }
}

/*******************************************************************************
 * @brief  Waits till the master and slave application is synced by creating delay
 * @param[in] time_ms Sync time in milliseconds
 * @return   None
*******************************************************************************/
static void wait_for_sync(uint16_t time_ms)
{
  sl_status_t status;
  uint32_t start_time, current_time;
  uint32_t end_time = time_ms * TIMER_FREQUENCY;

  status = sl_si91x_ulp_timer_start(TIMER_0);
  if (status != SL_STATUS_OK) {
    DEBUGOUT("sl_si91x_ulp_timer_start failed, error code: %ld", status);
  }
  status = sl_si91x_ulp_timer_get_count(TIMER_0, &start_time);
  if (status != SL_STATUS_OK) {
    DEBUGOUT("sl_si91x_ulp_timer_get_count failed, error code: %ld", status);
  }
  do {
    status = sl_si91x_ulp_timer_get_count(TIMER_0, &current_time);
    if (status != SL_STATUS_OK) {
      DEBUGOUT("sl_si91x_ulp_timer_get_count failed, error code: %ld", status);
    }
  } while (!((current_time - start_time) > end_time));
  sl_si91x_ulp_timer_stop(TIMER_0);
}

static uint32_t get_field_value(uint32_t reg_val, uint8_t msb, uint8_t lsb)
{
  uint32_t width = (uint32_t)(msb - lsb + 1U);
  uint32_t mask  = (width >= 32U) ? 0xFFFFFFFFU : ((1UL << width) - 1U);
  return (reg_val >> lsb) & mask;
}

static void emg_stream_poll(void)
{
  uint32_t status_reg;
  uint32_t pointer_diff;
  uint32_t fifo_empty;
  uint32_t emg_word;

  status_reg = readFromAFE(1, afe.POINTER_DIFF_MAIN_FIFO.address);
  pointer_diff = get_field_value(status_reg, afe.POINTER_DIFF_MAIN_FIFO.msb, afe.POINTER_DIFF_MAIN_FIFO.lsb);
  fifo_empty = get_field_value(status_reg, afe.MAIN_FIFO_EMPTY.msb, afe.MAIN_FIFO_EMPTY.lsb);

  if ((fifo_empty == 0U) && (pointer_diff > 0U)) {
    emg_word = readFromAFE(1, afe.MAIN_FIFO_READOUT_ADDR.address);
    emg_sample_count++;
    if ((emg_sample_count <= 20U) || ((emg_sample_count % 100U) == 0U)) {
      DEBUGOUT("EMG_SAMPLE[%lu]=0x%06lX (fifo=%lu)\n", emg_sample_count, emg_word & 0xFFFFFFUL, pointer_diff);
    }
  }
}

static boolean_t ssi_transfer_wait_complete(uint16_t timeout_ms)
{
  uint16_t elapsed_ms = 0;
  while ((ssi_master_transfer_complete == false) && (elapsed_ms < timeout_ms)) {
    wait_for_sync(1);
    elapsed_ms++;
  }
  return (ssi_master_transfer_complete == true) ? true : false;
}

static boolean_t ssi_run_loopback_pattern_test(void)
{
  static const uint8_t test_patterns[][2] = {
    { 0xAA, 0x55 },
    { 0x00, 0xFF },
    { 0x3C, 0xC3 },
    { 0x5A, 0xA5 },
  };
  sl_status_t status;
  uint32_t frame_len = sl_si91x_ssi_get_frame_length(ssi_driver_handle);
  uint8_t mask = (uint8_t)(0xFFU >> (8U - (frame_len >= 8U ? 8U : frame_len)));
  boolean_t pass = true;

  DEBUGOUT("NO_SLAVE_SELF_TEST: SSI loopback START\n");

  for (uint32_t i = 0; i < (sizeof(test_patterns) / sizeof(test_patterns[0])); i++) {
    ssi_master_tx_buffer[0] = test_patterns[i][0];
    ssi_master_tx_buffer[1] = test_patterns[i][1];
    ssi_master_rx_buffer[0] = 0U;
    ssi_master_rx_buffer[1] = 0U;
    ssi_master_transfer_complete = false;

    sl_si91x_ssi_set_slave_number((uint8_t)ssi_slave_number);
    status = sl_si91x_ssi_transfer_data(ssi_driver_handle,
                                        ssi_master_tx_buffer,
                                        ssi_master_rx_buffer,
                                        sizeof(ssi_master_tx_buffer) / size_factor);
    if (status != SL_STATUS_OK) {
      DEBUGOUT("NO_SLAVE_SELF_TEST: FAIL pattern %lu (transfer status=%lu)\n", i, status);
      pass = false;
      continue;
    }
    if (!ssi_transfer_wait_complete(SELF_TEST_TRANSFER_TIMEOUT_MS)) {
      DEBUGOUT("NO_SLAVE_SELF_TEST: FAIL pattern %lu (timeout)\n", i);
      pass = false;
      continue;
    }
    ssi_master_transfer_complete = false;

    if (((ssi_master_tx_buffer[0] & mask) == (ssi_master_rx_buffer[0] & mask))
        && ((ssi_master_tx_buffer[1] & mask) == (ssi_master_rx_buffer[1] & mask))) {
      DEBUGOUT("NO_SLAVE_SELF_TEST: PASS pattern %lu TX[%02X %02X] RX[%02X %02X]\n",
               i,
               ssi_master_tx_buffer[0],
               ssi_master_tx_buffer[1],
               ssi_master_rx_buffer[0],
               ssi_master_rx_buffer[1]);
    } else {
      DEBUGOUT("NO_SLAVE_SELF_TEST: FAIL pattern %lu TX[%02X %02X] RX[%02X %02X]\n",
               i,
               ssi_master_tx_buffer[0],
               ssi_master_tx_buffer[1],
               ssi_master_rx_buffer[0],
               ssi_master_rx_buffer[1]);
      pass = false;
    }
  }

  DEBUGOUT("NO_SLAVE_SELF_TEST: SSI loopback %s\n", pass ? "PASS" : "FAIL");
  return pass;
}

static boolean_t ssi_run_no_slave_self_test(void)
{
  boolean_t ssi_pass;
  boolean_t afe_pass;

  DEBUGOUT("NO_SLAVE_SELF_TEST: START\n");
  ssi_pass = ssi_run_loopback_pattern_test();
  afe_pass = afe_local_buffer_self_test() ? true : false;
  DEBUGOUT("NO_SLAVE_SELF_TEST: SUMMARY SSI=%s AFE_LOCAL=%s OVERALL=%s\n",
           ssi_pass ? "PASS" : "FAIL",
           afe_pass ? "PASS" : "FAIL",
           (ssi_pass && afe_pass) ? "PASS" : "FAIL");

  return (ssi_pass && afe_pass) ? true : false;
}
