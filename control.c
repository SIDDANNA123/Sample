#include <stdio.h>
#include <string.h>
#include "control.h"
#include "cmsis_os2.h"
#include "sl_utility.h"
#include "sl_sleeptimer.h"
#include "uart_example.h"
#include "sl_si91x_usart.h"
#include "Wifi_storage.h"
#include "pwm.h"
#include "sl_si91x_pwm.h"
#include "sl_pwm_instances.h"
#include "sl_si91x_peripheral_gpio.h"
#include "sl_gpio_board.h"
#include "sl_driver_gpio.h"
#include "sl_si91x_driver_gpio.h"
#include "rsi_debug.h"

#define HMI_RX_BUFFER_SIZE 128

#define SI91X_PWM_CLK_HZ 32000000UL

static const osThreadAttr_t control_thread_attr = {
    .name = "control_Task",
    .priority = osPriorityNormal,
    .stack_size = 1024};

extern volatile uint8_t hmi_rx_buffer[];
extern volatile uint8_t hmi_rx_index;

wifi_credentials_t creds;

static bool pwm_running = false;
static bool motor_direction_forward = true; // true = FWD, false = REV

static sl_si91x_gpio_pin_config_t sl_gpio_pin_config = {{SL_SI91X_GPIO_15_PORT, GPIO_PIN_NUMBER15}, GPIO_OUTPUT};
/* ================================================================
 * PWM helpers
 * ================================================================ */
static void pwm_set_percent(uint8_t percent)
{
    uint32_t freq = sl_pwm_channel_0_config.frequency;
    uint32_t period = SI91X_PWM_CLK_HZ / freq;
    uint32_t duty_count = (period * percent) / 100;
    sl_si91x_pwm_set_duty_cycle(duty_count, sl_pwm_channel_0_config.channel);
    printf("[PWM] %d%% = %lu counts\n", percent, duty_count);
}

static void pwm_start_from_speed(int speed)
{
    uint8_t duty;
    if (speed <= 0)
        return; // Safety check

    if (speed >= 1 && speed <= 5)
        duty = 50;
    else if (speed == 6)
        duty = 60;
    else if (speed == 7)
        duty = 70;
    else if (speed == 8)
        duty = 80;
    else if (speed == 9)
        duty = 90;
    else if (speed == 10)
        duty = 99;
    else
        duty = 0;

    printf("[PWM] Speed=%d Duty=%d%%\n", speed, duty);
    pwm_set_percent(duty);
    sl_si91x_pwm_start(sl_pwm_channel_0_config.channel);
    pwm_running = true;
}

static void pwm_stop_output(void)
{
    printf("entering\n");
    if (!pwm_running)
        return;
    sl_si91x_pwm_stop(sl_pwm_channel_0_config.channel);
    //  pwm_start_from_speed(0);
    pwm_running = false;
    printf("[PWM] Stopped\n");
    // HMI_OpenPage(0x0000);
}

static void motor_set_direction(bool forward)
{
    if (forward)
    {
        sl_gpio_driver_set_pin(&sl_gpio_pin_config.port_pin);
        printf("Motor Direction: FORWARD\n");
    }
    else
    {
        sl_gpio_driver_clear_pin(&sl_gpio_pin_config.port_pin);
        printf("Motor Direction: REVERSE\n");
    }
}

/* ================================================================
 * process_hmi_frame
 * ================================================================ */
void process_hmi_frame(uint8_t *frame, uint16_t length)
{
    if (length < 9)
        return;

    printf("\n[HMI FRAME] ");
    for (int i = 0; i < length; i++)
        printf("%02X ", frame[i]);
    printf("\n");

    if (frame[3] != 0x83)
        return;

    /* -------- START / STOP / END (VP 0x0866) -------- */
    if (frame[4] == 0x08 && frame[5] == 0x66)
    {
        uint8_t val = frame[8];
        if (val == 0x01)
        {
            printf("Start button pressed\n");
            int speed = extract_var_data(0x0844);
            printf("[CTRL] Speed: %d\n", speed);
            pwm_start_from_speed(speed);
        }
        else if (val == 0x02)
        {
            printf("Stop button pressed\n");
            pwm_stop_output();
            clear_var(0x0844); // Clear speed variable
        }
        else if (val == 0x06)
        {
            printf("End session pressed\n");
            pwm_stop_output();
            clear_var(0x0844); // Clear speed variable
        }
        clear_var(0x0866);
    }

    /* -------- PAUSE (VP 0xEAC9) — toggle direction -------- */
    else if (frame[4] == 0xEA && frame[5] == 0xC9)
    {
        printf("Pause Button pressed\n");

        pwm_stop_output(); // stop the motor
        osDelay(50);      

        motor_direction_forward = !motor_direction_forward;   //Flag toggle
        motor_set_direction(motor_direction_forward);         //set the direction

        osDelay(50);

        pwm_start_from_speed(extract_var_data(0x0844)); // restart the motor 
    }

    /* -------- HOME (VP 0x3000) -------- */
    else if (frame[4] == 0x30 && frame[5] == 0x00 && frame[8] == 0x01)
    {
        printf("Home/Restart pressed\n");
        pwm_stop_output();
    }

    /* -------- CLOSE/BACK (VP 0xEAD0) -------- */
    else if (frame[4] == 0xEA && frame[5] == 0xD0 && frame[8] == 0x01)
    {
        printf("Close/Back pressed\n");
        pwm_stop_output();
        clear_var(0x0844); // Clear speed variable
    }

    /* -------- WIFI -------- */
    else if (frame[5] == 0x04)
    {
        printf("WiFi credential request detected\n");
        memset(&creds, 0, sizeof(creds));
        extract_ASCII_Data((uint8_t *)creds.ssid, 0x0201);
        extract_ASCII_Data((uint8_t *)creds.password, 0x0101);
        printf("SSID: %s\n", creds.ssid);
        printf("PASS: %s\n", creds.password);
        clear_var(0x0004);
        if (strlen(creds.ssid) > 0)
        {
            // wifi_storage_save(creds.ssid, creds.password);
            if (hmi_mqtt_queue != NULL)
            {
                osStatus_t s = osMessageQueuePut(hmi_mqtt_queue, &creds, 0, 0);
                printf(s == osOK ? "[CTRL] Credentials sent\n" : "[CTRL] Queue put failed\n");
            }
        }
    }

    else if (frame[5] == 0x20)
        printf("SD sync Button Pressed\n");

    else if (frame[4] == 0x08 && frame[5] == 0x01)
        printf("Next Button Pressed\n");
}

/* ================================================================
 * control_task
 * ================================================================ */
void control_task(void *argument)
{
    UNUSED_PARAMETER(argument);
    uint8_t last_index = hmi_rx_index;
    uint8_t frame[HMI_RX_BUFFER_SIZE];
    uint8_t index = 0;
    printf("[CONTROL] Started\n");
    // bool forward = true;

    while (1)
    {
        /*Toggelling Code*/
        // if (forward)
        // {
        //     sl_gpio_driver_set_pin(&sl_gpio_pin_config.port_pin);
        //     forward=false;
        //     printf("Motor Direction: FORWARD\n");
        // }
        // else
        // {
        //     sl_gpio_driver_clear_pin(&sl_gpio_pin_config.port_pin);
        //     forward=true;
        //     printf("Motor Direction: REVERSE\n");
        // }

        // printf("GPIO toggled\n");

        // osDelay(100); // 1 second delay
        if (last_index != hmi_rx_index)
        {
            uint8_t byte = hmi_rx_buffer[last_index];
            last_index = (last_index + 1) % HMI_RX_BUFFER_SIZE;

            if (index == 0 && byte != 0x5A)
                continue;
            if (index == 1 && byte != 0xA5)
            {
                index = 0;
                continue;
            }

            frame[index++] = byte;
            if (index >= HMI_RX_BUFFER_SIZE)
                index = 0;

            if (index >= 3 && frame[0] == 0x5A && frame[1] == 0xA5)
            {
                uint8_t len = frame[2];
                if (index >= (uint8_t)(len + 3))
                {
                    process_hmi_frame(frame, len + 3);
                    index = 0;
                }
            }
        }
        osDelay(1);
    }
}

// void control_task(void *argument)
// {
//     UNUSED_PARAMETER(argument);

//     printf("[CONTROL] Started\n");

//     while (1)
//     {
//         /* Toggle GPIO */
//         sl_status_t status = sl_gpio_driver_toggle_pin(&sl_gpio_pin_config.port_pin);
//         if (status != SL_STATUS_OK)
//         {
//             printf("Toggle failed: %lu\n", status);
//         }

//         printf("GPIO toggled\n");

//         osDelay(1000);   // 1 second delay
//     }
// }
void control_init(void)
{
    pwm_example_init();
    sl_status_t status;

    /* Initialize GPIO driver */
    status = sl_gpio_driver_init();
    if (status != SL_STATUS_OK)
    {
        printf("GPIO driver init failed: %lu\n", status);
        return;
    }

    /* Configure pin */
    status = sl_gpio_set_configuration(sl_gpio_pin_config);
    if (status != SL_STATUS_OK)
    {
        printf("GPIO configuration failed: %lu\n", status);
        return;
    }

    printf("GPIO initialized successfully\n");
    osThreadNew(control_task, NULL, &control_thread_attr);
}