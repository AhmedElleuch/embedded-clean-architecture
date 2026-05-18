#include "FreeRtosAdapter.hpp"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/semphr.h"

void FreeRtosAdapter::delayMs(uint32_t ms)
{
    vTaskDelay(pdMS_TO_TICKS(ms));
}

void FreeRtosAdapter::taskCreate(const char *name, TaskFn fn, void *arg,
                                  uint32_t stackWords, int priority)
{
    xTaskCreate(fn, name, stackWords, arg, priority, nullptr);
}

void *FreeRtosAdapter::mutexCreate()
{
    return xSemaphoreCreateMutex();
}

void FreeRtosAdapter::mutexLock(void *mutex)
{
    xSemaphoreTake(static_cast<SemaphoreHandle_t>(mutex), portMAX_DELAY);
}

void FreeRtosAdapter::mutexUnlock(void *mutex)
{
    xSemaphoreGive(static_cast<SemaphoreHandle_t>(mutex));
}
