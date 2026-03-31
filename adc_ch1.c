/***************************************************************************/ /**
                                                                               * @file adc_static_mode_example.c
                                                                               * @brief ADC example for static mode of operation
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
#include "adc_ch1.h"
#include "rsi_debug.h"
#include "sl_adc_instances.h"
#include "sl_si91x_adc.h"
#include "sl_si91x_adc_common_config.h"
#include "rsi_rom_clks.h"

/*******************************************************************************
 ***************************  Defines / Macros  ********************************
 ******************************************************************************/
/* Core clock modification Macros */
#define ADC_MAX_OP_VALUE 4095 // Maximum output value get from adc data register
#define ADC_DATA_CLEAR 0xF7FF // Clear the data if 12th bit is enabled
#define VREF_VALUE 3.3        // reference voltage

#define MEDIAN_SAMPLE_COUNT 5
#define AVERAGE_SAMPLE_COUNT 4

static uint16_t adc_samples[MEDIAN_SAMPLE_COUNT];
static uint16_t median_samples[AVERAGE_SAMPLE_COUNT];

static uint8_t adc_sample_index = 0;
static uint8_t median_sample_index = 0;

/*******************************************************************************
 *************************** LOCAL VARIABLES   *******************************
 ******************************************************************************/
static float vref_value = (float)VREF_VALUE;
static boolean_t data_sample_complete_flag = false;
static int16_t adc_output[1];

/*******************************************************************************
 **********************  Local Function prototypes   ***************************
 ******************************************************************************/
static void callback_event(uint8_t event_channel, uint8_t event);

/*******************************************************************************
**************************   GLOBAL FUNCTIONS   *******************************
******************************************************************************/
static uint16_t average_filter(uint16_t *buf, uint8_t size)
{
  uint32_t sum = 0;

  for (uint8_t i = 0; i < size; i++)
  {
    sum += buf[i];
  }

  return (uint16_t)(sum / size);
}

static uint16_t median_filter(uint16_t *buf, uint8_t size)
{
  uint16_t temp;
  uint16_t sorted[MEDIAN_SAMPLE_COUNT];

  // Copy buffer
  for (uint8_t i = 0; i < size; i++)
  {
    sorted[i] = buf[i];
  }

  // Bubble sort
  for (uint8_t i = 0; i < size - 1; i++)
  {
    for (uint8_t j = 0; j < size - i - 1; j++)
    {
      if (sorted[j] > sorted[j + 1])
      {
        temp = sorted[j];
        sorted[j] = sorted[j + 1];
        sorted[j + 1] = temp;
      }
    }
  }

  // Return median
  return sorted[size / 2];
}

/*******************************************************************************
 * ADC example initialization function
 ******************************************************************************/
void adc_static_mode_init(void)
{
  sl_adc_version_t version;
  sl_status_t status;
#ifdef SLI_SI915
  sl_adc_channel_config.channel = SL_ADC_CHANNEL_2;
#else
  sl_adc_channel_config.channel = 0;
#endif

  do
  {
    // Version information of ADC driver
    version = sl_si91x_adc_get_version();
    DEBUGOUT("ADC version is fetched successfully \n");
    DEBUGOUT("API version is %d.%d.%d\n", version.release, version.major, version.minor);
    status = sl_si91x_adc_init(sl_adc_channel_config, sl_adc_config, vref_value);
    /* Due to calling trim_efuse API on ADC init in driver it will change the
      clock frequency, if we are not initialize the debug again it will print
      the garbage data in console output. */
    DEBUGINIT();    
    if (status != SL_STATUS_OK)
    {
      DEBUGOUT("sl_si91x_adc_init: Error Code : %lu \n", status);
      break;
    }
    DEBUGOUT("ADC Initialization Success\n");
    // Configure ADC channel.
    status = sl_si91x_adc_set_channel_configuration(sl_adc_channel_config, sl_adc_config);
    if (status != SL_STATUS_OK)
    {
      DEBUGOUT("sl_si91x_adc_channel_set_configuration: Error Code : %lu \n", status);
      break;
    }
    DEBUGOUT("ADC Channel Configuration Successfully \n");
    // Register user callback function
    status = sl_si91x_adc_register_event_callback(callback_event);
    if (status != SL_STATUS_OK)
    {
      DEBUGOUT("sl_si91x_adc_register_event_callback: Error Code : %lu \n", status);
      break;
    }
    DEBUGOUT("ADC user event callback registered successfully \n");
    status = sl_si91x_adc_start(sl_adc_config);
    if (status != SL_STATUS_OK)
    {
      DEBUGOUT("sl_si91x_adc_start: Error Code : %lu \n", status);
      break;
    }
    DEBUGOUT("ADC started Successfully\n");
  } while (false);
}

/*******************************************************************************
 * Function will run continuously and will wait for trigger
 ******************************************************************************/
void adc_static_mode_process_action(void)
{
  sl_status_t status;
  uint16_t adc_value;
  uint8_t channel_num;
  float vout = 0.0f;
  for (channel_num = 0; channel_num < sl_adc_config.num_of_channel_enable; channel_num++)
  {
    if (data_sample_complete_flag)
    {
      data_sample_complete_flag = false;
      status = sl_si91x_adc_read_data_static(sl_adc_channel_config, sl_adc_config, &adc_value);
      if (status != SL_STATUS_OK)
      {
        DEBUGOUT("sl_si91x_adc_read_data_static: Error Code : %lu \n", status);
      }
      // Store ADC samples for median filter
      adc_samples[adc_sample_index++] = adc_value;

      if (adc_sample_index >= MEDIAN_SAMPLE_COUNT)
      {

        adc_sample_index = 0;

        // Step 1: Median filtering
        uint16_t median_adc;
        median_adc = median_filter(adc_samples, MEDIAN_SAMPLE_COUNT);

        // Step 2: Store median value for averaging
        median_samples[median_sample_index++] = median_adc;

        // Step 3: Average median values
        if (median_sample_index >= AVERAGE_SAMPLE_COUNT)
        {

          median_sample_index = 0;

          uint16_t avg_adc;
          avg_adc = average_filter(median_samples, AVERAGE_SAMPLE_COUNT);

          adc_output[0] = (int16_t)avg_adc;

          // Existing sign handling (KEEP)
          if (adc_output[0] & SIGN_BIT)
          {
            adc_output[0] = (int16_t)(adc_output[0] & (ADC_DATA_CLEAR));
          }
          else
          {
            adc_output[0] = adc_output[0] | SIGN_BIT;
          }

          vout = (((float)adc_output[0] / (float)ADC_MAX_OP_VALUE) * vref_value);

          DEBUGOUT("ADC Channel[%d] Filtered voltage : %.3lf\n",
                   channel_num, (double)vout);
        }
      }
    }
  }
}

/*******************************************************************************
 * Callback event function
 * It is responsible for the event which are triggered by ADC interface
 * @param  event       : INTERNAL_DMA => Single channel data acquisition done.
 *                       ADC_STATIC_MODE_CALLBACK => Static mode adc data
 *                       acquisition done.
 ******************************************************************************/
static void callback_event(uint8_t event_channel, uint8_t event)
{
  (void)event_channel;
  if (event == SL_ADC_STATIC_MODE_EVENT)
  {
    data_sample_complete_flag = true;
  }
}
