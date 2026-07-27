#ifndef USER_H
#define	USER_H

#include <xc.h> 
#include <stdio.h>
#include "FreeRTOS.h"
#include "semphr.h"
#include "queue.h"
#include "stream_buffer.h"
#include "message_buffer.h"
#include "io.h"

#define MAX_TEMPERATURE 47

void vConfigApp(void);

void vTaskUART(void *pvParameters);

void vTaskADC(void *pvParameters);

void vTaskControl(void *pvParameters);

void vTaskAlarm(void *pvParameters);

void vTaskAlarmOverflow(void *pvParameters);

void vApplicationStackOverflowHook(TaskHandle_t xTask, char *pcTaskName);

void vOverflowFunction(void);


#endif	/* USER_H */

