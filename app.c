/***************************************************************************/ /**
                                                                               * @file
                                                                               * @brief Embedded MQTT Client Example Application
                                                                               *******************************************************************************
                                                                               * # License
                                                                               * <b>Copyright 2022 Silicon Laboratories Inc. www.silabs.com</b>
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

#include "sl_net.h"
#include "sl_utility.h"
#include "cmsis_os2.h"
#include "sl_constants.h"
#include "sl_mqtt_client.h"
#include "cacert.pem.h"
#include "sl_wifi.h"
#include "string.h"
#include "sl_status.h"
#include "sl_net.h"
#include "sl_net_default_values.h"
#include "uart_example.h"
#include "i2c_leader_example.h"
#include "TCA6416A.h"
#include "sd_card.h"
#include "pwm.h"
#include "limit_switch.h"
#include "adc_ch1.h"
#include "adafruit_ws2812.h"
#include "adafruit_ws2812_color.h"
#include "dac.h"
#include "control.h"
#include "Wifi_storage.h"
#include "ssi_master.h"

#define MAX_SSID_LEN 32
#define MAX_PASS_LEN 64

char dynamic_ssid[MAX_SSID_LEN];
char dynamic_password[MAX_PASS_LEN];

#if (defined(SLI_SI917))
#include "rsi_debug.h"
#include "sl_si91x_gspi.h"
#else
#include "sl_spidrv_instances.h"
#include "app_log.h"
#endif

#if defined(SLI_SI917)
#define app_printf(...) DEBUGOUT(__VA_ARGS__)
#else
#define app_printf(...) app_log(__VA_ARGS__)
#endif

// ws2812 related variables
static mikroe_spi_handle_t app_spi_instance = NULL;
static sl_gspi_instance_t gspi_instance = SL_GSPI_MASTER;
// User defined variables
uint8_t ssid[100];
uint8_t pass[100];
// uint8_t Patient_id[100];

// to get MAC address(user defined)
static char device_mac_str[18]; // "AA:BB:CC:DD:EE:FF"Initial commit: Si91x MQTT calibration client
static char mqtt_client_id[40];
// User defined variables
static char mqtt_pub_topic[128];
static char mqtt_sub_topic[128];
osMessageQueueId_t hmi_mqtt_queue;
// osMessageQueueId_t hmi_mqtt_queue;
// user defined structures
typedef struct
{
  char patient_id[20];
  uint8_t session_id;
  uint8_t mode;
  uint8_t sensor_type;
  uint16_t min_angle;
  uint16_t max_angle;
  uint8_t speed;
  uint16_t avg_rest;
  uint16_t avg_wrist_up;
  uint8_t difficulty;
  uint8_t total_cycle;
} mqtt_calibration_msg_t;

// User Defined Structrue to store screen data
//  typedef struct Data {
//    uint16_t Mode;
//    uint16_t Min_angle;
//    uint16_t Motion;
//    uint16_t Speed;
//    uint16_t calibSpeed;
//    uint16_t Difficulty;
//    uint16_t Sensor_type;
//    uint16_t Rest_time;
//  } Sensor_t;

// User defined Structure to store raw EMG data
//  typedef struct sessRaw {
//    float_t Sensor_value = -1;
//    uint16_t Difficulty = 0;
//    uint16_t Cycle = 0;
//    uint16_t CycleStep = 0;
//    int16_t Threshold = -1;
//    long adc;
//    int Average_wrist_up;
//    int Avreage_rest;
//  } SessionData;
//  SessionData sessData;

// user defined functions to prepare and build calibration message
void prepare_calibration_message(mqtt_calibration_msg_t *msg)
{
  strcpy(msg->patient_id, "P001");
  msg->session_id = 10;
  msg->mode = 1;
  msg->sensor_type = 0;
  msg->min_angle = 15;
  msg->max_angle = 95;
  msg->speed = 9;
  msg->avg_rest = 50;
  msg->avg_wrist_up = 150;
  msg->difficulty = 1;
  msg->total_cycle = 2;
}

// Build calibration payload string
void build_calibration_payload(char *buffer,
                               uint32_t buffer_len,
                               mqtt_calibration_msg_t *msg)
{
  snprintf(buffer, buffer_len,
           "%s:%d:%d:%d:%d:%d:%d:%d:%d:%d:%d",
           msg->patient_id,
           msg->session_id,
           msg->mode,
           msg->sensor_type,
           msg->min_angle,
           msg->max_angle,
           msg->speed,
           msg->avg_rest,
           msg->avg_wrist_up,
           msg->difficulty,
           msg->total_cycle);
}

/******************************************************
 *                    Constants
 ******************************************************/

#ifdef SLI_SI91X_ENABLE_IPV6
#define MQTT_BROKER_IP "2401:4901:1290:10de::1000"
#else
// #define MQTT_BROKER_IP "10.168.50.51"
// #define MQTT_BROKER_IP "srv639883.hstgr.cloud"
// #define MQTT_BROKER_IP "145.223.23.182"
#define MQTT_BROKER_IP "98.130.126.97"
#endif

// #define MQTT_BROKER_PORT 8886
#define MQTT_BROKER_PORT 1883

#define CLIENT_PORT 1

// #define CLIENT_ID "WISECONNECT-SDK-MQTT-CLIENT-ID"
#define CLIENT_ID "SI91X-8C8B48FDE9C4"

// #define TOPIC_TO_BE_SUBSCRIBED "THERMOSTAT-DATA\0"
// #define TOPIC_TO_BE_SUBSCRIBED "devices/8C:8B:48:FD:E9:C4/calibration/response"     //old topic
#define TOPIC_TO_BE_SUBSCRIBED "dev/devices/8C:8B:48:FD:E9:C4/calibration/response" // new topic
#define QOS_OF_SUBSCRIPTION SL_MQTT_QOS_LEVEL_1

// #define PUBLISH_TOPIC          "WISECONNECT_SDK_TOPIC"
// #define PUBLISH_TOPIC          "devices/8C:8B:48:FD:E9:C4/calibration/request"    //old topic
#define PUBLISH_TOPIC "dev/devices/8C:8B:48:FD:E9:C4/calibration/request" // new topic
// #define PUBLISH_MESSAGE        "Lorem ipsum dolor sit amet, consectetur adipiscing elit, sed do"
// #define PUBLISH_MESSAGE        "rami19890604:5:1:0:20:75:8:70:700:3:5"
#define PUBLISH_MESSAGE "sidd20020502:5:1:0:20:75:8:70:700:3:5"
// #define QOS_OF_PUBLISH_MESSAGE 0
#define QOS_OF_PUBLISH_MESSAGE SL_MQTT_QOS_LEVEL_0 // user defined

#define IS_DUPLICATE_MESSAGE 0
// #define IS_MESSAGE_RETAINED  1
#define IS_MESSAGE_RETAINED 0
// #define IS_CLEAN_SESSION     1
#define IS_CLEAN_SESSION 0

#define LAST_WILL_TOPIC "WISECONNECT-SDK-MQTT-CLIENT-LAST-WILL"
#define LAST_WILL_MESSAGE "WISECONNECT-SDK-MQTT-CLIENT has been disconnect from network"
#define QOS_OF_LAST_WILL 1
#define IS_LAST_WILL_RETAINED 1

#define ENCRYPT_CONNECTION 0
#define CERTIFICATE_INDEX 1
// #define KEEP_ALIVE_INTERVAL    2000
#define KEEP_ALIVE_INTERVAL 60
#define MQTT_CONNECT_TIMEOUT 5000
#define MQTT_KEEPALIVE_RETRIES 0

// #define SEND_CREDENTIALS 0
#define SEND_CREDENTIALS 1

// #define USERNAME "username"
// #define PASSWORD "password"

// userr defined (old credentials)
//  #define USERNAME "device1"
//  #define PASSWORD "device1@4321"
// new credentials (22-01-2026)
#define USERNAME "dev_user_device"
#define PASSWORD "dev@device_1"

/******************************************************
 *               Variable Definitions
 ******************************************************/

const osThreadAttr_t thread_attributes = {
    .name = "app",
    .attr_bits = 0,
    .cb_mem = 0,
    .cb_size = 0,
    .stack_mem = 0,
    .stack_size = 2048,
    .priority = osPriorityLow,
    .tz_module = 0,
    .reserved = 0,
};

static const sl_wifi_device_configuration_t wifi_mqtt_client_configuration = {
    .boot_option = LOAD_NWP_FW,
    .mac_address = NULL,
    .band = SL_SI91X_WIFI_BAND_2_4GHZ,
    .boot_config = {.oper_mode = SL_SI91X_CLIENT_MODE,
                    .coex_mode = SL_SI91X_WLAN_ONLY_MODE,
                    .feature_bit_map = (SL_SI91X_FEAT_SECURITY_PSK | SL_SI91X_FEAT_AGGREGATION),
                    .tcp_ip_feature_bit_map = (SL_SI91X_TCP_IP_FEAT_DHCPV4_CLIENT | SL_SI91X_TCP_IP_FEAT_DNS_CLIENT | SL_SI91X_TCP_IP_FEAT_SSL | SL_SI91X_TCP_IP_FEAT_EXTENSION_VALID
#ifdef SLI_SI91X_ENABLE_IPV6
                                               | SL_SI91X_TCP_IP_FEAT_DHCPV6_CLIENT | SL_SI91X_TCP_IP_FEAT_IPV6
#endif
                                               ),
                    .custom_feature_bit_map = (SL_SI91X_CUSTOM_FEAT_EXTENTION_VALID),
                    .ext_custom_feature_bit_map = (SL_SI91X_EXT_FEAT_SSL_VERSIONS_SUPPORT | SL_SI91X_EXT_FEAT_XTAL_CLK | SL_SI91X_EXT_FEAT_UART_SEL_FOR_DEBUG_PRINTS | MEMORY_CONFIG
                                                   // #if defined(SLI_SI917) || defined(SLI_SI915)
                                                   //                                                    | SL_SI91X_EXT_FEAT_FRONT_END_SWITCH_PINS_ULP_GPIO_4_5_0
                                                   // #endif
                                                   ),
                    .bt_feature_bit_map = 0,
                    .ext_tcp_ip_feature_bit_map =
                        (SL_SI91X_EXT_TCP_IP_WINDOW_SCALING | SL_SI91X_EXT_TCP_IP_TOTAL_SELECTS(10) | SL_SI91X_EXT_TCP_IP_FEAT_SSL_THREE_SOCKETS | SL_SI91X_EXT_TCP_IP_FEAT_SSL_MEMORY_CLOUD | SL_SI91X_EXT_EMB_MQTT_ENABLE),
                    .ble_feature_bit_map = 0,
                    .ble_ext_feature_bit_map = 0,
                    .config_feature_bit_map = 0}};

sl_mqtt_client_t client = {0};

uint8_t is_execution_completed = 0;

sl_mqtt_client_credentials_t *client_credentails = NULL;

sl_mqtt_client_configuration_t mqtt_client_configuration = {.is_clean_session = IS_CLEAN_SESSION,
                                                            .client_id = (uint8_t *)CLIENT_ID,
                                                            .client_id_length = strlen(CLIENT_ID),
#if ENCRYPT_CONNECTION
                                                            .tls_flags = SL_MQTT_TLS_ENABLE | SL_MQTT_TLS_TLSV_1_2 | SL_MQTT_TLS_CERT_INDEX_1,
#endif
                                                            .client_port = CLIENT_PORT};

sl_mqtt_broker_t mqtt_broker_configuration = {
    .port = MQTT_BROKER_PORT,
    .is_connection_encrypted = ENCRYPT_CONNECTION,
    .connect_timeout = MQTT_CONNECT_TIMEOUT,
    .keep_alive_interval = KEEP_ALIVE_INTERVAL,
    .keep_alive_retries = MQTT_KEEPALIVE_RETRIES,
};

sl_mqtt_client_message_t message_to_be_published = {
    .qos_level = QOS_OF_PUBLISH_MESSAGE,
    .is_retained = IS_MESSAGE_RETAINED,
    .is_duplicate_message = IS_DUPLICATE_MESSAGE,
    // .topic                = (uint8_t *)PUBLISH_TOPIC,
    .topic = NULL,
    // .topic_length         = strlen(PUBLISH_TOPIC),
    .topic_length = 0,
    .content = NULL,
    .content_length = 0,
};

sl_mqtt_client_last_will_message_t last_will_message = {
    .is_retained = IS_LAST_WILL_RETAINED,
    .will_qos_level = QOS_OF_LAST_WILL,
    .will_topic = (uint8_t *)LAST_WILL_TOPIC,
    .will_topic_length = strlen(LAST_WILL_TOPIC),
    .will_message = (uint8_t *)LAST_WILL_MESSAGE,
    .will_message_length = strlen(LAST_WILL_MESSAGE),
};

/******************************************************
 *               Function Declarations
 ******************************************************/
static void application_start(void *argument);
void mqtt_client_message_handler(void *client, sl_mqtt_client_message_t *message, void *context);
void mqtt_client_event_handler(void *client, sl_mqtt_client_event_t event, void *event_data, void *context);
void mqtt_client_error_event_handler(void *client, sl_mqtt_client_error_status_t *error);
void mqtt_client_cleanup();
void print_char_buffer(char *buffer, uint32_t buffer_length);
sl_status_t mqtt_example();

/******************************************************
 *               Function Definitions
 ******************************************************/

// // User defined UART task to read SSID and PASS from HMI
// void hmi_uart_task(void *argument)
// {
//   (void)argument;

//   while (1)
//   {
//     printf("[HMI] waiting for data...\r\n");
//     extract_ASCII_Data(ssid, 0x0201);
//     printf("SSID: %s\r\n", ssid);
//     osDelay(1000);
//     extract_ASCII_Data(pass, 0x0101);
//     printf("PASS: %s\r\n", pass);
//     osDelay(3000);
//   }
// }

void app_init(const void *unused)
{
  // UART initialization (user defined)
  // adc_static_mode_init();    // ADC initialization
  // dac_init();                // DAC initialization
  uart_example_init(); // UART initialization
  // i2c_leader_example_init(); // I2C initialization
  // sd_card_init();            // SD Card initialization
  // pwm_example_init();        // PWM initialization
  // limit_switch_init();       // Limit switch initialization
  // wifi_storage_init();      //NVM3
  ssi_master_init(); // SSI Master initialization
  // WS2812 initialization
  // app_printf("========WS2812 Addressable LED Example========\n");
#if defined(SLI_SI917)
  app_spi_instance = &gspi_instance;
#else
  app_spi_instance = sl_spidrv_mikroe_handle;
#endif
  ws2812_init(app_spi_instance);
  // app_printf("WS2812: initialized 0x%02lX.\n", ws2812_init(app_spi_instance));

  // 1️⃣ CREATE QUEUE FIRST
  hmi_mqtt_queue = osMessageQueueNew(
      3,
      sizeof(wifi_credentials_t),
      NULL);

  if (hmi_mqtt_queue == NULL)
  {
    printf("Queue creation failed!\r\n");
    return;
  }
  // Start UART/HMI thread
  control_init();
  UNUSED_PARAMETER(unused);
  osThreadNew((osThreadFunc_t)application_start, NULL, &thread_attributes);
}

// User Defined
void app_process_action(void)
{
  pwm_example_process_action();     // PWM process action
  limit_switch_process_action();    // Limit switch process action
  adc_static_mode_process_action(); // ADC process action
  dac_process_action();             // DAC process action
                                    // WS2812 process action
  ws2812_set_specific_led(0, red);
  sl_sleeptimer_delay_millisecond(500);
  ws2812_set_specific_led(0, green);
  sl_sleeptimer_delay_millisecond(500);
  ws2812_set_specific_led(0, blue);
  sl_sleeptimer_delay_millisecond(500);
}

// static void application_start(void *argument)
// {
//   // UNUSED_PARAMETER(argument);
//   // sl_status_t status;

//   // /**  Origina code */
//   // uint8_t rx_ssid[50] = {0};
//   // uint8_t rx_pass[50] = {0};

//   // while (1)
//   // {
//   //   if (osMessageQueueGet(hmi_mqtt_queue,
//   //                         rx_ssid,
//   //                         NULL,
//   //                         osWaitForever) == osOK)
//   //   {
//   //     printf("[MQTT] SSID received: %s\r\n", rx_ssid);

//   //   }
//   //   osDelay(1000);
//   //   if (osMessageQueueGet(hmi_mqtt_queue,
//   //                         rx_pass,
//   //                         NULL,
//   //                         osWaitForever) == osOK)
//   //   {
//   //     printf("[MQTT] PASS received: %s\r\n", rx_pass);
//   //   }
//   // status = sl_net_init(SL_NET_WIFI_CLIENT_INTERFACE, &wifi_mqtt_client_configuration, NULL, NULL);
//   // if (status != SL_STATUS_OK && status != SL_STATUS_ALREADY_INITIALIZED)
//   // {
//   //   printf("Failed to start Wi-Fi client interface: 0x%lx\r\n", status);
//   //   return;
//   // }
//   // printf("\r\nWi-Fi client interface up Success\r\n");

//   // // use defined added(status != SL_STATUS_ALREADY_INITIALIZED && status != SL_STATUS_BUSY )
//   // status = sl_net_up(SL_NET_WIFI_CLIENT_INTERFACE, SL_NET_DEFAULT_WIFI_CLIENT_PROFILE_ID);
//   // if (status != SL_STATUS_OK && status != SL_STATUS_ALREADY_INITIALIZED &&
//   //     status != SL_STATUS_BUSY)
//   // {
//   //   printf("Failed to bring Wi-Fi client interface up: 0x%lx\r\n", status);
//   //    Show_icon(0x1000, 0x0002);
//   //   return;
//   // }
//   // else
//   // {

//   // printf("Wi-Fi client connected\r\n");
//   // Show_icon(0x1000, 0x0003);
//   // //       osDelay(200);
//   // printf("Connected SSID: %s\r\n", DEFAULT_WIFI_CLIENT_PROFILE_SSID);
//   // }

//   /*** Till here Original code ***/

//   UNUSED_PARAMETER(argument);
//   sl_status_t status;

//   wifi_credentials_t received_wifi;

//   osMessageQueueGet(hmi_mqtt_queue,
//                     &received_wifi,
//                     NULL,
//                     osWaitForever);

//   // strcpy((char *)received_wifi.ssid, "TEST123");
//   // strcpy((char *)received_wifi.password, "12345678");
//   printf("SSID: %s\r\n", received_wifi.ssid);
//   printf("PASS: %s\r\n", received_wifi.password);
//   printf("\n===== Dynamic WiFi Using Network Manager =====\n");

//   strcpy(dynamic_ssid, received_wifi.ssid);
//   strcpy(dynamic_password, received_wifi.password);

//   printf("SSID     : %s\n", dynamic_ssid);
//   printf("Password : %s\n", dynamic_password);

//   // -------------------------------------------------
//   // Init Network Manager (loads defaults)
//   // -------------------------------------------------
//   status = sl_net_init(SL_NET_WIFI_CLIENT_INTERFACE,
//                        &wifi_mqtt_client_configuration,
//                        NULL,
//                        NULL);

//   if (status != SL_STATUS_OK &&
//       status != SL_STATUS_ALREADY_INITIALIZED)
//   {
//     printf("Init failed: 0x%lx\n", status);
//     return;
//   }

//   printf("Init success\n");

//   // -------------------------------------------------
//   // OVERRIDE DEFAULT PASSWORD
//   // -------------------------------------------------
//   status = sl_net_set_credential(
//       SL_NET_DEFAULT_WIFI_CLIENT_CREDENTIAL_ID,
//       SL_NET_WIFI_PSK,
//       dynamic_password,
//       strlen(dynamic_password));

//   if (status != SL_STATUS_OK)
//   {
//     printf("Credential override failed: 0x%lx\n", status);
//     return;
//   }

//   printf("Password updated\n");

//   // -------------------------------------------------
//   // Create new profile with dynamic SSID
//   // -------------------------------------------------
//   sl_net_wifi_client_profile_t new_profile =
//       DEFAULT_WIFI_CLIENT_PROFILE;

//   // Copy SSID into array
//   memcpy(new_profile.config.ssid.value,
//          dynamic_ssid,
//          strlen(dynamic_ssid));

//   new_profile.config.ssid.length = strlen(dynamic_ssid);

//   // Overwrite profile
//   status = sl_net_set_profile(
//       SL_NET_WIFI_CLIENT_INTERFACE,
//       SL_NET_DEFAULT_WIFI_CLIENT_PROFILE_ID,
//       &new_profile);

//   if (status != SL_STATUS_OK)
//   {
//     printf("Profile override failed: 0x%lx\n", status);
//     return;
//   }

//   printf("Profile updated\n");

//   // -------------------------------------------------
//   // Connect
//   // -------------------------------------------------
//   status = sl_net_up(
//       SL_NET_WIFI_CLIENT_INTERFACE,
//       SL_NET_DEFAULT_WIFI_CLIENT_PROFILE_ID);

//   if (status != SL_STATUS_OK)
//   {
//     printf("WiFi connect failed: 0x%lx\n", status);
//     Show_icon(0x1000, 0x0002); // WIFI OFF
//     return;
//   }

//   printf("WiFi connected successfully!\n");
//   Show_icon(0x1000, 0x0003); // WIFI ON
//                              // printf("Wi-Fi client connected\r\n");

//   sl_mac_address_t mac = {0};
//   // sl_status_t status;

//   status = sl_wifi_get_mac_address(SL_WIFI_CLIENT_INTERFACE, &mac);

//   snprintf(device_mac_str, sizeof(device_mac_str),
//            "%02X:%02X:%02X:%02X:%02X:%02X",
//            mac.octet[0], mac.octet[1], mac.octet[2],
//            mac.octet[3], mac.octet[4], mac.octet[5]);

//   if (status == SL_STATUS_OK)
//   {
//     printf("Wi-Fi MAC Address: %02X:%02X:%02X:%02X:%02X:%02X\r\n",
//            mac.octet[0], mac.octet[1], mac.octet[2],
//            mac.octet[3], mac.octet[4], mac.octet[5]);
//   }
//   else
//   {
//     printf("Failed to get MAC address\r\n");
//   }

//   // User defined to set client ID with MAC address
//   snprintf(mqtt_client_id, sizeof(mqtt_client_id),
//            "SIWG917-%s", device_mac_str);

//   mqtt_client_configuration.client_id =
//       (uint8_t *)mqtt_client_id;

//   mqtt_client_configuration.client_id_length =
//       strlen(mqtt_client_id);

//   // User defined to set publish and subscribe topic with MAC address
//   snprintf(mqtt_pub_topic, sizeof(mqtt_pub_topic),
//            "dev/devices/%s/calibration/request", device_mac_str); // changed topic on 22-01-2026 from deveices/... to dev/devices/..

//   snprintf(mqtt_sub_topic, sizeof(mqtt_sub_topic),
//            "dev/devices/%s/calibration/response", device_mac_str); // changed topic on 22-01-2026 from deveices/... to dev/devices/..

//   message_to_be_published.topic =
//       (uint8_t *)mqtt_pub_topic;

//   message_to_be_published.topic_length =
//       strlen(mqtt_pub_topic);
//   // User defined end

//   mqtt_example();

//   while (1)
//   {
// #if defined(SL_CATALOG_POWER_MANAGER_PRESENT)
//     // Let the CPU go to sleep if the system allows it.
//     sl_power_manager_sleep();
// #else
//     osDelay(osWaitForever);
// #endif
//   }
// }

/*Testing*/

/*
 * CHANGES TO app.c — only application_start() and app_init() need modification.
 * Everything else stays the same.
 *
 * Add these two includes near the top of app.c:
 *   #include "wifi_storage.h"
 */

// static void application_start(void *argument)
// {
//     UNUSED_PARAMETER(argument);
//     sl_status_t status;

//     wifi_credentials_t creds;
//     memset(&creds, 0, sizeof(creds));

//     /* ----------------------------------------------------------
//      * STEP 1: Try to load saved credentials from NVM3 flash.
//      *         This is the Si91x equivalent of:
//      *           readSettingsFromEEPROM(ssid, pass);
//      * ---------------------------------------------------------- */
//     bool has_saved = wifi_storage_load(creds.ssid, creds.password);

//     if (has_saved && strlen(creds.ssid) > 0)
//     {
//         printf("[APP] Found saved credentials — SSID: %s\n", creds.ssid);
//         printf("[APP] Connecting without waiting for HMI...\n");
//     }
//     else
//     {
//         /* ----------------------------------------------------------
//          * STEP 2: No saved credentials — wait for user to enter them
//          *         on the HMI screen. control_task will:
//          *           a) extract from HMI via UART
//          *           b) save to NVM3
//          *           c) put on this queue
//          * ---------------------------------------------------------- */
//         printf("[APP] No saved credentials - waiting for HMI input...\n");

//         osStatus_t qs = osMessageQueueGet(hmi_mqtt_queue,
//                                           &creds,
//                                           NULL,
//                                           osWaitForever);
//         if (qs != osOK) {
//             printf("[APP] Queue receive failed\n");
//             return;
//         }
//         printf("[APP] Credentials received from HMI - SSID: %s\n", creds.ssid);
//     }

//     /* ----------------------------------------------------------
//      * STEP 3: Connect to WiFi.
//      *         Equivalent to Arduino's setupWiFi() / WiFi.begin()
//      * ---------------------------------------------------------- */
// // connect_wifi:
//     strcpy(dynamic_ssid,     creds.ssid);
//     strcpy(dynamic_password, creds.password);

//     printf("[APP] Connecting to SSID: %s\n", dynamic_ssid);

//     status = sl_net_init(SL_NET_WIFI_CLIENT_INTERFACE,
//                          &wifi_mqtt_client_configuration, NULL, NULL);
//     if (status != SL_STATUS_OK && status != SL_STATUS_ALREADY_INITIALIZED) {
//         printf("[APP] sl_net_init failed: 0x%lx\n", status);
//         // goto wifi_failed;
//     }

//     status = sl_net_set_credential(SL_NET_DEFAULT_WIFI_CLIENT_CREDENTIAL_ID,
//                                    SL_NET_WIFI_PSK,
//                                    dynamic_password,
//                                    strlen(dynamic_password));
//     if (status != SL_STATUS_OK) {
//         printf("[APP] set_credential failed: 0x%lx\n", status);
//         // goto wifi_failed;
//     }

//     sl_net_wifi_client_profile_t new_profile = DEFAULT_WIFI_CLIENT_PROFILE;
//     memcpy(new_profile.config.ssid.value, dynamic_ssid, strlen(dynamic_ssid));
//     new_profile.config.ssid.length = strlen(dynamic_ssid);

//     status = sl_net_set_profile(SL_NET_WIFI_CLIENT_INTERFACE,
//                                 SL_NET_DEFAULT_WIFI_CLIENT_PROFILE_ID,
//                                 &new_profile);
//     if (status != SL_STATUS_OK) {
//         printf("[APP] set_profile failed: 0x%lx\n", status);
//         // goto wifi_failed;
//     }

//     status = sl_net_up(SL_NET_WIFI_CLIENT_INTERFACE,
//                        SL_NET_DEFAULT_WIFI_CLIENT_PROFILE_ID);
//     if (status != SL_STATUS_OK) {
//         printf("[APP] WiFi connect failed: 0x%lx\n", status);
//         // goto wifi_failed;
//     }

//     /* ----------------------------------------------------------
//      * STEP 4: Connected — equivalent to Arduino's WL_CONNECTED block
//      * ---------------------------------------------------------- */
//     printf("[APP] WiFi connected!\n");
//     Show_icon(0x1000, 0x0003); /* WiFi ON icon */

//     /* Get MAC and build MQTT topics */
//     sl_mac_address_t mac = {0};
//     sl_wifi_get_mac_address(SL_WIFI_CLIENT_INTERFACE, &mac);
//     snprintf(device_mac_str, sizeof(device_mac_str),
//              "%02X:%02X:%02X:%02X:%02X:%02X",
//              mac.octet[0], mac.octet[1], mac.octet[2],
//              mac.octet[3], mac.octet[4], mac.octet[5]);
//     printf("[APP] MAC: %s\n", device_mac_str);

//     snprintf(mqtt_client_id,  sizeof(mqtt_client_id),  "SIWG917-%s", device_mac_str);
//     snprintf(mqtt_pub_topic,  sizeof(mqtt_pub_topic),  "dev/devices/%s/calibration/request",  device_mac_str);
//     snprintf(mqtt_sub_topic,  sizeof(mqtt_sub_topic),  "dev/devices/%s/calibration/response", device_mac_str);

//     mqtt_client_configuration.client_id        = (uint8_t *)mqtt_client_id;
//     mqtt_client_configuration.client_id_length = strlen(mqtt_client_id);
//     message_to_be_published.topic              = (uint8_t *)mqtt_pub_topic;
//     message_to_be_published.topic_length       = strlen(mqtt_pub_topic);

//     mqtt_example();

//     /* ----------------------------------------------------------
//      * STEP 5: Reconnect loop — equivalent to Arduino's:
//      *           while(1) { if(disconnected) setupWiFi(); delay(1000); }
//      *
//      * mqtt_example() → mqtt_client_event_handler calls mqtt_example()
//      * again on SL_MQTT_CLIENT_DISCONNECTED_EVENT, so reconnect is
//      * already handled inside the MQTT layer. This loop just keeps
//      * the task alive (equivalent to Arduino's while(1)/delay).
//      * ---------------------------------------------------------- */
//     while (1)
//     {
//         osDelay(osWaitForever);
//     }
//     return;

// // wifi_failed:
//     /* ----------------------------------------------------------
//      * WiFi connection failed — show disconnect icon and wait for
//      * user to re-enter credentials on HMI.
//      * Equivalent to Arduino's: Wifi_disconnect = true; setupWiFi();
//      * ---------------------------------------------------------- */
//     printf("[APP] WiFi failed — waiting for new credentials from HMI\n");
//     Show_icon(0x1000, 0x0002); /* WiFi OFF icon */

//     memset(&creds, 0, sizeof(creds));
//     osStatus_t qs = osMessageQueueGet(hmi_mqtt_queue, &creds, NULL, osWaitForever);
//     if (qs == osOK) {
//         printf("[APP] New credentials received — retrying\n");
//         /* Save the new credentials so next boot uses them */
//         wifi_storage_save(creds.ssid, creds.password);
//         // goto connect_wifi;
//     }
// }

/* Changed at 23-02-26 (mqtt commented)*/
static bool wifi_initialized = false;

static bool try_wifi_connect(const char *ssid, const char *password)
{
  sl_status_t status;

  if (wifi_initialized)
  {
    printf("[WIFI] Deinit previous session\n");
    sl_net_deinit(SL_NET_WIFI_CLIENT_INTERFACE);
    wifi_initialized = false;
    osDelay(300);
  }

  printf("[WIFI] Connecting to SSID: %s\n", ssid);

  status = sl_net_init(SL_NET_WIFI_CLIENT_INTERFACE,
                       &wifi_mqtt_client_configuration, NULL, NULL);
  if (status != SL_STATUS_OK && status != SL_STATUS_ALREADY_INITIALIZED)
  {
    printf("[WIFI] Init failed: 0x%lx\n", status);
    return false;
  }
  wifi_initialized = true;

  status = sl_net_set_credential(SL_NET_DEFAULT_WIFI_CLIENT_CREDENTIAL_ID,
                                 SL_NET_WIFI_PSK,
                                 password, strlen(password));
  if (status != SL_STATUS_OK)
  {
    printf("[WIFI] Credential set failed: 0x%lx\n", status);
    return false;
  }

  sl_net_wifi_client_profile_t profile = DEFAULT_WIFI_CLIENT_PROFILE;
  memset(profile.config.ssid.value, 0, sizeof(profile.config.ssid.value));
  memcpy(profile.config.ssid.value, ssid, strlen(ssid));
  profile.config.ssid.length = strlen(ssid);

  status = sl_net_set_profile(SL_NET_WIFI_CLIENT_INTERFACE,
                              SL_NET_DEFAULT_WIFI_CLIENT_PROFILE_ID,
                              &profile);
  if (status != SL_STATUS_OK)
  {
    printf("[WIFI] Profile set failed: 0x%lx\n", status);
    return false;
  }

  status = sl_net_up(SL_NET_WIFI_CLIENT_INTERFACE,
                     SL_NET_DEFAULT_WIFI_CLIENT_PROFILE_ID);
  if (status != SL_STATUS_OK)
  {
    printf("[WIFI] Connect failed: 0x%lx\n", status);
    return false;
  }

  return true;
}

static void application_start(void *argument)
{
  UNUSED_PARAMETER(argument);

  wifi_credentials_t creds;
  bool connected = false;
  bool creds_loaded = false;

  memset(&creds, 0, sizeof(creds));

  // if (wifi_storage_load(creds.ssid, creds.password) && strlen(creds.ssid) > 0)
  // {
  //     printf("[APP] Saved SSID: %s\n", creds.ssid);
  //     creds_loaded = true;
  // }
  // else
  // {
  //     printf("[APP] No saved credentials - waiting for HMI\n");
  //     Show_icon(0x1000, 0x0002);
  // }

  while (!connected)
  {
    if (!creds_loaded)
    {
      printf("[APP] Waiting for credentials from screen...\n");

      /* Flush stale queue entries so we get FRESH credentials */
      wifi_credentials_t stale;
      while (osMessageQueueGet(hmi_mqtt_queue, &stale, NULL, 0) == osOK)
      {
      }

      if (osMessageQueueGet(hmi_mqtt_queue, &creds, NULL, osWaitForever) != osOK)
      {
        osDelay(500);
        continue;
      }
      printf("[APP] Got SSID: %s\n", creds.ssid);
    }

    strcpy(dynamic_ssid, creds.ssid);
    strcpy(dynamic_password, creds.password);

    if (try_wifi_connect(dynamic_ssid, dynamic_password))
    {
      connected = true;
      // wifi_storage_save(creds.ssid, creds.password);
      Show_icon(0x1000, 0x0003);
      printf("[APP] WiFi connected!\n");
    }
    else
    {
      Show_icon(0x1000, 0x0002);
      printf("[APP] Failed — re-enter credentials on screen\n");

      if (creds_loaded)
      {
        // wifi_storage_clear();
        printf("[APP] Bad saved creds cleared\n");
      }

      creds_loaded = false;
      memset(&creds, 0, sizeof(creds));
      osDelay(500);
    }
  }

  /* Connected — MAC + MQTT topics */
  sl_mac_address_t mac = {0};
  sl_wifi_get_mac_address(SL_WIFI_CLIENT_INTERFACE, &mac);
  snprintf(device_mac_str, sizeof(device_mac_str),
           "%02X:%02X:%02X:%02X:%02X:%02X",
           mac.octet[0], mac.octet[1], mac.octet[2],
           mac.octet[3], mac.octet[4], mac.octet[5]);
  printf("[APP] MAC: %s\n", device_mac_str);

  snprintf(mqtt_client_id, sizeof(mqtt_client_id), "SIWG917-%s", device_mac_str);
  snprintf(mqtt_pub_topic, sizeof(mqtt_pub_topic),
           "dev/devices/%s/calibration/request", device_mac_str);
  snprintf(mqtt_sub_topic, sizeof(mqtt_sub_topic),
           "dev/devices/%s/calibration/response", device_mac_str);

  mqtt_client_configuration.client_id = (uint8_t *)mqtt_client_id;
  mqtt_client_configuration.client_id_length = strlen(mqtt_client_id);
  message_to_be_published.topic = (uint8_t *)mqtt_pub_topic;
  message_to_be_published.topic_length = strlen(mqtt_pub_topic);

  // mqtt_example();

  /* Keep-alive loop — check for new credentials from HMI */
  while (1)
  {
    wifi_credentials_t new_creds;
    if (osMessageQueueGet(hmi_mqtt_queue, &new_creds, NULL, 0) == osOK && strlen(new_creds.ssid) > 0)
    {
      printf("[APP] New credentials — switching to: %s\n", new_creds.ssid);
      strcpy(dynamic_ssid, new_creds.ssid);
      strcpy(dynamic_password, new_creds.password);

      if (try_wifi_connect(dynamic_ssid, dynamic_password))
      {
        // wifi_storage_save(new_creds.ssid, new_creds.password);
        Show_icon(0x1000, 0x0003);
        printf("[APP] Switched!\n");
      }
      else
      {
        Show_icon(0x1000, 0x0002);
        printf("[APP] Switch failed\n");
      }
    }
    osDelay(1000);
  }
}

void mqtt_client_cleanup()
{
  SL_CLEANUP_MALLOC(client_credentails);
  is_execution_completed = 1;
}

void mqtt_client_message_handler(void *client, sl_mqtt_client_message_t *message, void *context)
{
  UNUSED_PARAMETER(context);
  UNUSED_PARAMETER(client);
  // sl_status_t status;
  printf("Message Received on Topic: ");

  print_char_buffer((char *)message->topic, message->topic_length);
  print_char_buffer((char *)message->content, message->content_length);

  // Commented on 22-12-2025

  // status = sl_mqtt_client_unsubscribe(client,
  //                                     (uint8_t *)TOPIC_TO_BE_SUBSCRIBED,
  //                                     strlen(TOPIC_TO_BE_SUBSCRIBED),
  //                                     0,
  //                                     TOPIC_TO_BE_SUBSCRIBED);
  // if (status != SL_STATUS_IN_PROGRESS) {
  //   printf("Failed to unsubscribe : 0x%lx\r\n", status);

  //   mqtt_client_cleanup();
  //   return;
  // }
}

void print_char_buffer(char *buffer, uint32_t buffer_length)
{
  for (uint32_t index = 0; index < buffer_length; index++)
  {
    printf("%c", buffer[index]);
  }

  printf("\r\n");
}

// User defined (publish calibration request)
void publish_calibration_request(sl_mqtt_client_t *mqtt_client)
{
  mqtt_calibration_msg_t msg;
  static char payload[128];

  prepare_calibration_message(&msg);
  build_calibration_payload(payload, sizeof(payload), &msg);

  message_to_be_published.content = (uint8_t *)payload;

  message_to_be_published.content_length = strlen(payload);

  sl_status_t status =
      sl_mqtt_client_publish(mqtt_client,
                             &message_to_be_published,
                             0,
                             &message_to_be_published);

  if (status != SL_STATUS_IN_PROGRESS)
  {
    printf("MQTT publish failed: 0x%lx\r\n", status);
  }
  else
  {
    printf("MQTT Message/payload sent: %s\r\n", payload);
  }
}

void mqtt_client_error_event_handler(void *client, sl_mqtt_client_error_status_t *error)
{
  UNUSED_PARAMETER(client);
  printf("Terminating program, Error: %d\r\n", *error);
  mqtt_client_cleanup();
}

void mqtt_client_event_handler(void *client, sl_mqtt_client_event_t event, void *event_data, void *context)
{
  printf("MQTT Event Received: %d\n", event);

  switch (event)
  {
  case SL_MQTT_CLIENT_CONNECTED_EVENT:
  {
    sl_status_t status;
    printf("Connected to MQTT broker\r\n");
    status = sl_mqtt_client_subscribe(client,
                                      // (uint8_t *)TOPIC_TO_BE_SUBSCRIBED,
                                      (uint8_t *)mqtt_sub_topic,
                                      strlen(mqtt_sub_topic),
                                      QOS_OF_SUBSCRIPTION,
                                      0,
                                      mqtt_client_message_handler,
                                      mqtt_sub_topic);
    if (status != SL_STATUS_IN_PROGRESS)
    {
      printf("Failed to subscribe : 0x%lx\r\n", status);

      // mqtt_client_cleanup();
      return;
    }

    // status = sl_mqtt_client_publish(client, &message_to_be_published, 0, &message_to_be_published);
    // if (status != SL_STATUS_IN_PROGRESS) {
    //   printf("Failed to publish message: 0x%lx\r\n", status);

    //   mqtt_client_cleanup();
    //   return;
    // }

    break;
  }

  case SL_MQTT_CLIENT_MESSAGE_PUBLISHED_EVENT:
  {
    sl_mqtt_client_message_t *published_message = (sl_mqtt_client_message_t *)context;

    printf("Published message successfully on topic: ");
    print_char_buffer((char *)published_message->topic, published_message->topic_length);
    break;
  }

  case SL_MQTT_CLIENT_SUBSCRIBED_EVENT:
  {
    // sl_status_t status;
    //  status = sl_mqtt_client_publish(client, &message_to_be_published, 0, &message_to_be_published);
    // if (status != SL_STATUS_IN_PROGRESS) {
    //   printf("Failed to publish message: 0x%lx\r\n", status);

    //   // mqtt_client_cleanup();
    //   return;
    // }

    char *subscribed_topic = (char *)context;

    printf("Subscribed to Topic: %s\r\n", subscribed_topic);
    publish_calibration_request((sl_mqtt_client_t *)client); // User defined
    break;
  }

  case SL_MQTT_CLIENT_UNSUBSCRIBED_EVENT:
  {
    char *unsubscribed_topic = (char *)context;

    printf("Unsubscribed from topic: %s\r\n", unsubscribed_topic);

    // sl_mqtt_client_disconnect(client, 0);
    break;
  }

  case SL_MQTT_CLIENT_DISCONNECTED_EVENT:
  {
    printf("Disconnected from MQTT broker, reconnecting\r\n");
    mqtt_example(); // User defined or trigger reconnect task

    mqtt_client_cleanup();
    break;
  }

  case SL_MQTT_CLIENT_ERROR_EVENT:
  {
    mqtt_client_error_event_handler(client, (sl_mqtt_client_error_status_t *)event_data);
    break;
  }
  default:
    break;
  }
}

sl_status_t mqtt_example()
{
  sl_status_t status;

  if (ENCRYPT_CONNECTION)
  {
    // Load SSL CA certificate
    status = sl_net_set_credential(SL_NET_TLS_SERVER_CREDENTIAL_ID(CERTIFICATE_INDEX),
                                   SL_NET_SIGNING_CERTIFICATE,
                                   cacert,
                                   sizeof(cacert) - 1);
    if (status != SL_STATUS_OK)
    {
      printf("\r\nLoading TLS CA certificate in to FLASH Failed, Error Code : 0x%lX\r\n", status);
      return status;
    }
    printf("\r\nLoad TLS CA certificate at index %d Success\r\n", CERTIFICATE_INDEX);
  }

  if (SEND_CREDENTIALS)
  {
    uint16_t username_length, password_length;

    username_length = strlen(USERNAME);
    password_length = strlen(PASSWORD);

    uint32_t malloc_size = sizeof(sl_mqtt_client_credentials_t) + username_length + password_length;

    client_credentails = malloc(malloc_size);
    if (client_credentails == NULL)
      return SL_STATUS_ALLOCATION_FAILED;
    memset(client_credentails, 0, malloc_size);
    client_credentails->username_length = username_length;
    client_credentails->password_length = password_length;

    memcpy(&client_credentails->data[0], USERNAME, username_length);
    memcpy(&client_credentails->data[username_length], PASSWORD, password_length);

    status = sl_net_set_credential(SL_NET_MQTT_CLIENT_CREDENTIAL_ID(0),
                                   SL_NET_MQTT_CLIENT_CREDENTIAL,
                                   client_credentails,
                                   malloc_size);

    if (status != SL_STATUS_OK)
    {
      mqtt_client_cleanup();
      printf("Failed to set credentials: 0x%lx\r\n ", status);

      return status;
    }
    printf("Set credentials Success \r\n ");

    free(client_credentails);
    mqtt_client_configuration.credential_id = SL_NET_MQTT_CLIENT_CREDENTIAL_ID(0);
  }

  status = sl_mqtt_client_init(&client, mqtt_client_event_handler);
  if (status != SL_STATUS_OK)
  {
    printf("Failed to init mqtt client: 0x%lx\r\n", status);

    mqtt_client_cleanup();
    return status;
  }
  printf("Init mqtt client Success \r\n");

#ifdef SLI_SI91X_ENABLE_IPV6
  unsigned char hex_addr[SL_IPV6_ADDRESS_LENGTH] = {0};
  status = sl_inet_pton6(MQTT_BROKER_IP,
                         MQTT_BROKER_IP + strlen(MQTT_BROKER_IP),
                         hex_addr,
                         (unsigned int *)mqtt_broker_configuration.ip.ip.v6.value);
  if (status != 0x1)
  {
    printf("\r\nIPv6 conversion failed.\r\n");
    mqtt_client_cleanup();
    return status;
  }
  mqtt_broker_configuration.ip.type = SL_IPV6;
#else
  status = sl_net_inet_addr(MQTT_BROKER_IP, &mqtt_broker_configuration.ip.ip.v4.value);
  if (status != SL_STATUS_OK)
  {
    printf("Failed to convert IP address \r\n");

    mqtt_client_cleanup();
    return status;
  }
  mqtt_broker_configuration.ip.type = SL_IPV4;
#endif

  status =
      sl_mqtt_client_connect(&client, &mqtt_broker_configuration, &last_will_message, &mqtt_client_configuration, 0);
  if (status != SL_STATUS_IN_PROGRESS)
  {
    printf("Failed to connect to mqtt broker: 0x%lx\r\n", status);

    mqtt_client_cleanup();
    return status;
  }
  printf("Connect to mqtt broker Success \r\n");

  // while (!is_execution_completed) {
  //   osThreadYield();
  // }
  while (1)
  {
    osDelay(1000); // keep MQTT alive
  }

  printf("Example execution completed \r\n");

  return SL_STATUS_OK;
}
