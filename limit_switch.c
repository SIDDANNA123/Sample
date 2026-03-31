/*******************************************************************************
 * @file  gpio_example.c
 * @brief GPIO example
 *******************************************************************************
 * # License
 * <b>Copyright 2022 Silicon Laboratories Inc. www.silabs.com</b>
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
/**============================================================================
 * @brief : This file contains example application for GPIO example
 * @section Description :
 * This application demonstrates the HP pin interrupt and toggling of HP GPIO pin.
 ============================================================================**/
#include "limit_switch.h"
#include "sl_si91x_driver_gpio.h"
#include "sl_gpio_board.h"
#include "rsi_debug.h"

/*******************************************************************************
 ***************************  Defines / Macros  ********************************
 ******************************************************************************/
#define AVL_INTR_NO 0 // available interrupt number
#define INT_CH 0      // GPIO Pin interrupt 0
#define INT_CH1 1     // GPIO Pin interrupt 1
#define INT_CH2 2     // GPIO Pin interrupt 2
#define INT_CH3 3     // GPIO Pin interrupt 3
#define INT_CH4 4     // New interrupt channel for INT̅ pin

volatile bool ext_int_event = false;

#define motor_stop_immediate() \
  sl_gpio_driver_clear_pin(&sl_gpio_pin_config.port_pin);

#define motor_run() \
  sl_gpio_driver_toggle_pin(&sl_gpio_pin_config.port_pin);

static int32_t position = 0;

#define SW_MIN_POS 85
#define SW_MAX_POS 100

// user defined structure to hold limit switch status
typedef struct
{
  volatile bool hw_min_hit;
  volatile bool hw_max_hit;
  bool sw_min_hit;
  bool sw_max_hit;
} limit_status_t;

static limit_status_t limits = {0};

/*******************************************************************************
 ********************************   ENUMS   ************************************
 ******************************************************************************/

/*******************************************************************************
 *************************** LOCAL VARIABLES   *********************************
 ******************************************************************************/
// Define GPIO port and pin for HP instance. Here SL_SI91X_GPIO_6_PORT corresponds to GPIO pin 6's port number : 0.
// This is defined to '0' which is PORT_A and GPIO_PIN_NUMBER6 refers to GPIO pin number 6.
// Same representation followed for other port and pins.
static sl_si91x_gpio_pin_config_t sl_gpio_pin_config = {{SL_SI91X_GPIO_10_PORT, GPIO_PIN_NUMBER10}, GPIO_OUTPUT};
// Define GPIO port and pin for HP instance. Here SL_SI91X_GPIO_11_PORT corresponds to GPIO pin 11's port number : 0.
// This is defined to '0' which is PORT_A and GPIO_PIN_NUMBER11 refers to GPIO pin number 11.
// Same representation followed for other port and pins.
// static sl_si91x_gpio_pin_config_t sl_gpio_pin_config1 = {{SL_SI91X_GPIO_11_PORT, GPIO_PIN_NUMBER11}, GPIO_INPUT};

// user defined for hw limit switch
static sl_si91x_gpio_pin_config_t sl_gpio_hw_min =
    {{SL_SI91X_GPIO_56_PORT, GPIO_PIN_NUMBER56}, GPIO_INPUT};

static sl_si91x_gpio_pin_config_t sl_gpio_hw_max =
    {{SL_SI91X_GPIO_57_PORT, GPIO_PIN_NUMBER57}, GPIO_INPUT};

// user defined for sw limit switch
static sl_si91x_gpio_pin_config_t sl_gpio_sw_min =
    {{SL_SI91X_ULP_GPIO_9_PORT, SL_SI91X_ULP_GPIO_9_PIN}, GPIO_INPUT};

static sl_si91x_gpio_pin_config_t sl_gpio_sw_max =
    {{SL_SI91X_ULP_GPIO_8_PORT, SL_SI91X_ULP_GPIO_8_PIN}, GPIO_INPUT};

static sl_si91x_gpio_pin_config_t sl_gpio_ext_int =
    {{SL_SI91X_ULP_GPIO_2_PORT, SL_SI91X_ULP_GPIO_2_PIN}, GPIO_INPUT};

/*******************************************************************************
 **********************  Local Function prototypes   ***************************
 ******************************************************************************/
static void gpio_pin_interrupt0_callback(uint32_t pin_intr);
static void gpio_pin_interrupt1_callback(uint32_t pin_intr);

/*******************************************************************************
 **************************   GLOBAL FUNCTIONS   *******************************
 ******************************************************************************/
/*******************************************************************************
 * GPIO example initialization function. It initializes clock, pin mode,
 * direction and configures pin interrupt
 ******************************************************************************/
void limit_switch_init(void)
{
  sl_status_t status;

  do
  {
    // Initialize the GPIOs by clearing all interrupts initially
    status = sl_gpio_driver_init();
    if (status != SL_STATUS_OK)
    {
      // Prints GPIO initialization fails
      DEBUGOUT("sl_gpio_driver_init, Error code: %lu\r\n", status);
      break; // breaks if error occurs
    }
    DEBUGOUT("GPIO driver initialization is successful \r\n");
    // Configure GPIO pin 6 using pin configuration API.
    // Using this API by default GPIO mode is set as MODE 0. If any other mode is selected for any GPIO use
    // corresponding API sl_gpio_driver_set_pin_mode() is for mode setting.
    status = sl_gpio_set_configuration(sl_gpio_pin_config);
    if (status != SL_STATUS_OK)
    {
      // Prints if pin configuration fails
      DEBUGOUT("sl_gpio_set_configuration, Error code: %lu\r\n", status);
      break; // breaks if error occurs
    }
    DEBUGOUT("GPIO driver set pin configuration is successful \r\n");

    // Enable input with pull
    // sl_gpio_driver_set_pin_mode(
    //     &sl_gpio_hw_min.port_pin,
    //     SL_GPIO_MODE_INPUT_PULL,0);

    // // Select pull-down (default LOW)
    // sl_gpio_driver_clear_pin(&sl_gpio_hw_min.port_pin);
    // Configure GPIO pin 11 using pin configuration API.
    // Using this API by default GPIO mode is set as MODE 0. If any other mode is selected for any GPIO use
    // corresponding API sl_gpio_driver_set_pin_mode() is for mode setting.
    // status = sl_gpio_set_configuration(sl_gpio_pin_config1);
    // if (status != SL_STATUS_OK)
    // {
    //   // Prints if pin configuration fails
    //   DEBUGOUT("sl_gpio_set_configuration, Error code: %lu\r\n", status);
    //   break; // breaks if error occurs
    // }
    // DEBUGOUT("GPIO driver set pin configuration is successful \r\n");

    // user defined
    status = sl_gpio_set_configuration(sl_gpio_hw_min);
    //  sl_gpio_driver_set_pin_mode(
    //   &sl_gpio_hw_min.port_pin,
    //   SL_GPIO_MODE_INPUT_PULL,0);
    if (status != SL_STATUS_OK)
    {
      // Prints if pin configuration fails
      DEBUGOUT("sl_gpio_set_configuration, Error code: %lu\r\n", status);
      break; // breaks if error occurs
    }
    DEBUGOUT("GPIO driver set pin configuration is successful \r\n");

    status = sl_gpio_set_configuration(sl_gpio_hw_max);
    if (status != SL_STATUS_OK)
    {
      // Prints if pin configuration fails
      DEBUGOUT("sl_gpio_set_configuration, Error code: %lu\r\n", status);
      break; // breaks if error occurs
    }
    DEBUGOUT("GPIO driver set pin configuration is successful \r\n");

    status = sl_gpio_set_configuration(sl_gpio_sw_min);
    if (status != SL_STATUS_OK)
    {
      // Prints if pin configuration fails
      DEBUGOUT("sl_gpio_set_configuration, Error code: %lu\r\n", status);
      break; // breaks if error occurs
    }
    DEBUGOUT("GPIO driver set pin configuration is successful \r\n");

    status = sl_gpio_set_configuration(sl_gpio_sw_max);
    if (status != SL_STATUS_OK)
    {
      // Prints if pin configuration fails
      DEBUGOUT("sl_gpio_set_configuration, Error code: %lu\r\n", status);
      break; // breaks if error occurs
    }
    DEBUGOUT("GPIO driver set pin configuration is successful \r\n");

    status = sl_gpio_set_configuration(sl_gpio_ext_int);
    if (status != SL_STATUS_OK)
    {
      // Prints if pin configuration fails
      DEBUGOUT("sl_gpio_set_configuration, Error code: %lu\r\n", status);
      break; // breaks if error occurs
    }
    DEBUGOUT("GPIO driver set pin configuration is successful \r\n");
    // Configure pin interrupt for GPIO pin. The pin interrupt in this application is performed using external triggering from button.
    // Press button1 for triggering HP GPIO instance pin interrupt
    // status = sl_gpio_driver_configure_interrupt(&sl_gpio_pin_config1.port_pin,
    //                                             INT_CH,
    //                                             (sl_gpio_interrupt_flag_t)SL_GPIO_INTERRUPT_RISE_EDGE,
    //                                             (sl_gpio_irq_callback_t)&gpio_pin_interrupt0_callback,
    //                                             AVL_INTR_NO);

    // User defined for hw limit switch
    //  HW MIN interrupt
    status = sl_gpio_driver_configure_interrupt(
        &sl_gpio_hw_min.port_pin,
        INT_CH,
        (sl_gpio_interrupt_flag_t)SL_GPIO_INTERRUPT_RISE_EDGE,
        (sl_gpio_irq_callback_t)&gpio_pin_interrupt0_callback,
        AVL_INTR_NO);
    if (status != SL_STATUS_OK)
    {
      DEBUGOUT("sl_gpio_configure_pin_interrupt, Error code: %lu\r\n", status);
      break;
    }
    DEBUGOUT("GPIO driver interrupt configure is successful \r\n");

    // HW MAX interrupt
    status = sl_gpio_driver_configure_interrupt(
        &sl_gpio_hw_max.port_pin,
        INT_CH1,
        (sl_gpio_interrupt_flag_t)SL_GPIO_INTERRUPT_RISE_EDGE,
        (sl_gpio_irq_callback_t)&gpio_pin_interrupt0_callback, // need to define this function
        AVL_INTR_NO);

    if (status != SL_STATUS_OK)
    {
      DEBUGOUT("sl_gpio_configure_pin_interrupt, Error code: %lu\r\n", status);
      break;
    }
    DEBUGOUT("GPIO driver interrupt configure is successful \r\n");

    // user defined for sw limit switch
    // SW MIN interrupt
    status = sl_gpio_driver_configure_interrupt(
        &sl_gpio_sw_min.port_pin,
        INT_CH2,
        (sl_gpio_interrupt_flag_t)SL_GPIO_INTERRUPT_FALL_EDGE,
        (sl_gpio_irq_callback_t)&gpio_pin_interrupt1_callback,
        AVL_INTR_NO);
    if (status != SL_STATUS_OK)
    {
      DEBUGOUT("sl_gpio_configure_pin_interrupt, Error code: %lu\r\n", status);
      break;
    }
    DEBUGOUT("GPIO driver interrupt configure is successful \r\n");

    // SW MAX interrupt
    status = sl_gpio_driver_configure_interrupt(
        &sl_gpio_sw_max.port_pin,
        INT_CH3,
        (sl_gpio_interrupt_flag_t)SL_GPIO_INTERRUPT_FALL_EDGE,
        (sl_gpio_irq_callback_t)&gpio_pin_interrupt1_callback,
        AVL_INTR_NO);
    if (status != SL_STATUS_OK)
    {
      DEBUGOUT("sl_gpio_configure_pin_interrupt, Error code: %lu\r\n", status);
      break;
    }
    DEBUGOUT("GPIO driver interrupt configure is successful \r\n");

    // EXTERNAL INT̅ pin interrupt configuration
    status = sl_gpio_driver_configure_interrupt(
        &sl_gpio_ext_int.port_pin,
        INT_CH4,
        (sl_gpio_interrupt_flag_t)SL_GPIO_INTERRUPT_FALL_EDGE, // INT̅ is active-low
        (sl_gpio_irq_callback_t)&gpio_pin_interrupt0_callback,
        AVL_INTR_NO);

  } while (false);
}

// user defined function to check software limits
static void check_software_limits(void)
{
  limits.sw_min_hit = (position <= SW_MIN_POS);
  limits.sw_max_hit = (position >= SW_MAX_POS);
}

/*******************************************************************************
 * Function will run continuously in while loop and toggles GPIO pin 6
 ******************************************************************************/
void limit_switch_process_action(void)
{
  // sl_status_t status;
  // status = sl_gpio_driver_toggle_pin(&sl_gpio_pin_config.port_pin); // Toggle HP GPIO pin 6
  // if (status != SL_STATUS_OK) {
  //   // Prints if toggling pin fails
  //   DEBUGOUT("sl_gpio_toggle_pin, Error code: %lu\r\n", status);
  //   return;
  // }
  // // Prints indicating successful pin toggle
  // DEBUGOUT("HP GPIO driver toggle pin is successful \r\n");

  // if (button1_pressed)
  // {
  //   button1_pressed = false;

  //   sl_gpio_driver_toggle_pin(&sl_gpio_pin_config.port_pin);
  //   DEBUGOUT("Button pressed -> LED toggled on GPIO 10\r\n");
  // }

  check_software_limits();

  // HARD STOP – hardware limit
  if (limits.hw_min_hit)
  {
    limits.hw_min_hit = false;
    DEBUGOUT("HW MIN limit hit\r\n");
    // motor_stop_immediate(); // replace with LED OFF for now
    // motor_run();
    sl_gpio_driver_toggle_pin(&sl_gpio_pin_config.port_pin);
    DEBUGOUT("Button pressed -> LED toggled on GPIO 6\r\n");
    return;
  }

  if (limits.hw_max_hit)
  {
    limits.hw_max_hit = false;
    DEBUGOUT("HW MAX limit hit\r\n");
    motor_stop_immediate(); // replace with LED OFF for now
    return;
  }

  // SOFT STOP – software limit
  if (limits.sw_min_hit)
  {
    limits.sw_min_hit = false;
    // Business logic for SW MIN hit
    //  motor_stop_smooth(); // LED slow blink (optional)
    return;
  }

  if (limits.sw_max_hit)
  {
    limits.sw_max_hit = false;
    // Business logic for SW MAX hit
    //  motor_stop_smooth(); // LED slow blink (optional)
    return;
  }

  if (ext_int_event)
  {
    ext_int_event = false;

    // Read I2C status register
    // Update HMI
    // Clear interrupt at device
  }

  // NORMAL operation
  motor_run(); // toggle LED / enable motor

  position++;
}

/*******************************************************************************
 *   This API handles GPIO pin interrupt 0 request
 ******************************************************************************/
// static void gpio_pin_interrupt0_callback(uint32_t pin_intr)
// {
//   // if (pin_intr == PIN_INTR_0) {
//   //   // This is with respect to ISR context. Debugout might cause issues sometimes.
//   //   DEBUGOUT("gpio pin interrupt0\r\n");
//   // }
//   if (pin_intr == PIN_INTR_0)
//   {
//     button1_pressed = true;
//   }
// }

static void gpio_pin_interrupt0_callback(uint32_t pin_intr)
{
  switch (pin_intr)
  {
  case PIN_INTR_0: // HW MIN
    printf("HW MIN limit switch triggered\r\n");
    limits.hw_min_hit = true;
    break;

  case PIN_INTR_1: // HW MAX
    printf("HW MAX limit switch triggered\r\n");
    limits.hw_max_hit = true;
    break;

  case PIN_INTR_4: // External INT̅ pin
    printf("External INT pin triggered\r\n");
    ext_int_event = true; // flag for HMI / I2C handling
    break;

  default:
    break;
  }
}

static void gpio_pin_interrupt1_callback(uint32_t pin_intr)
{
  switch (pin_intr)
  {
  case PIN_INTR_2: // SW MIN
    printf("SW MIN limit switch triggered\r\n");
    limits.sw_min_hit = true;
    break;

  case PIN_INTR_3: // SW MAX
    printf("SW MAX limit switch triggered\r\n");
    limits.sw_max_hit = true;
    break;

  default:
    break;
  }
}