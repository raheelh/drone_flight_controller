
#include <stdio.h>
#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"
#include "semphr.h"

QueueHandle_t g_queue;
SemaphoreHandle_t g_mutex;

typedef enum
{
    EVENT_SENSOR = 0,
    EVENT_CONTROL,
    EVENT_ALERT
} EventType;

void SafeLog(const char* message)
{
    if (xSemaphoreTake(g_mutex, portMAX_DELAY))
    {
        printf("[LOG] %s\n", message);
        xSemaphoreGive(g_mutex);
    }
}

void SensorTask(void* params)
{
    while (1)
    {
        vTaskDelay(pdMS_TO_TICKS(500));

        EventType event = EVENT_SENSOR;

        xQueueSend(g_queue, &event, 0);

        SafeLog("Sensor event generated.");
    }
}

void ControlTask(void* params)
{
    EventType event;

    while (1)
    {
        if (xQueueReceive(g_queue, &event, portMAX_DELAY))
        {
            switch(event)
            {
                case EVENT_SENSOR:
                    SafeLog("Control task processed sensor data.");
                    break;

                case EVENT_CONTROL:
                    SafeLog("Control action executed.");
                    break;

                case EVENT_ALERT:
                    SafeLog("Alert handled.");
                    break;
            }
        }
    }
}

void MonitorTask(void* params)
{
    while (1)
    {
        vTaskDelay(pdMS_TO_TICKS(2000));

        SafeLog("Heartbeat OK.");
    }
}

int main(void)
{
    printf("RTOS Project Starting...\n");

    g_queue = xQueueCreate(10, sizeof(EventType));

    g_mutex = xSemaphoreCreateMutex();

    if (g_queue == NULL || g_mutex == NULL)
    {
        printf("Initialization failed.\n");
        return -1;
    }

    xTaskCreate(SensorTask, "SensorTask", 1024, NULL, 2, NULL);

    xTaskCreate(ControlTask, "ControlTask", 2048, NULL, 3, NULL);

    xTaskCreate(MonitorTask, "MonitorTask", 1024, NULL, 1, NULL);

    vTaskStartScheduler();

    while (1)
    {
    }

    return 0;
}
