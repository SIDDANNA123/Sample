#ifndef CONTROL_H_
#define CONTROL_H_

#include "cmsis_os2.h"
extern osMessageQueueId_t hmi_mqtt_queue;
typedef struct
{
    char ssid[32];
    char password[64];
} wifi_credentials_t;

void control_init(void);
void control_task(void *argument);

#endif /* CONTROL_H_ */
