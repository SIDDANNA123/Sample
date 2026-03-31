/***************************************************************************//**
 * @file main.c
 * @brief main() function.
 *******************************************************************************
 * # License
 * <b>Copyright 2025 Silicon Laboratories Inc. www.silabs.com</b>
 *******************************************************************************
 *
 * SPDX-License-Identifier: Zlib
 *
 * The licensor of this software is Silicon Laboratories Inc.
 *
 * This software is provided 'as-is', without any express or implied
 * warranty. In no event will the authors be held liable for any damages
 * arising from the use of this software.
 *
 * Permission is granted to anyone to use this software for any purpose,
 * including commercial applications, and to alter it and redistribute it
 * freely, subject to the following restrictions:
 *
 * 1. The origin of this software must not be misrepresented; you must not
 *    claim that you wrote the original software. If you use this software
 *    in a product, an acknowledgment in the product documentation would be
 *    appreciated but is not required.
 * 2. Altered source versions must be plainly marked as such, and must not be
 *    misrepresented as being the original software.
 * 3. This notice may not be removed or altered from any source distribution.
 *
 ******************************************************************************/
#include "sl_main_init.h"
#include "sl_main_kernel.h"
#include "uart_example.h"
#include "cmsis_os2.h"
#include <stdio.h>
// #include "i2c_leader_example.h"
// #include "TCA6416A.h"
// #include "sd_card.h"
#include "pwm.h"
#include "app.h"

// uint8_t ssid[100];
// uint8_t pass[100];

int main(void)
{
  // printf("In Main Loop\r\n");
  // Initialize Silicon Labs device, system, service(s) and protocol stack(s).
  sl_main_second_stage_init();
  // component initialization will take place there.
  
  printf("Build Date: %s, Build Time: %s\r\n", __DATE__, __TIME__);

  // UART initialization (user defined)
  // uart_example_init();
  // i2c_leader_example_init(); 
  // sd_card_init(); 
  // pwm_example_init();
  app_init();   

//   // User defined (Testing the app process_action in main loop)
//   while (1) {
//     // Silicon Labs components process action routine
//     // must be called from the super loop.
//     // sl_main_process_action();
//  adc_static_mode_process_action();
//     // User provided code. Application process.
//     app_process_action();
//   }
 
  while (sl_main_start_task_should_continue()) {
    // i++;
    //  sl_system_process_action();
    // printf("In Main Loop %d\r\n", i);  
    app_process_action();
    // pwm_example_process_action();

  //   while (1) {
  //    printf("[HMI] waiting for data...\r\n");
  //   extract_ASCII_Data(ssid, 0x0201);
  //   printf("SSID: %s\r\n", ssid);

  //   osDelay(1000);

  //   extract_ASCII_Data(pass, 0x0101);
  //   printf("PASS: %s\r\n", pass);

  //   osDelay(3000);
  // }

  //   extract_ASCII_Data(Patient_id, 0x0301);
  //   printf("Patient ID: %s\n", Patient_id);
  }
}
