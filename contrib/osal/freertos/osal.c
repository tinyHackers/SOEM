/*
 * This software is dual-licensed under GPLv3 and a commercial
 * license. See the file LICENSE.md distributed with this software for
 * full license information.
 */

#include <stdlib.h>
#include <string.h>
#include "osal.h"
#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"

void osal_get_monotonic_time(ec_timet *ts)
{
   TickType_t ticks = xTaskGetTickCount();
   ts->tv_sec = ticks / configTICK_RATE_HZ;
   ts->tv_nsec = (ticks % configTICK_RATE_HZ) * (1000000000 / configTICK_RATE_HZ);
}

ec_timet osal_current_time(void)
{
   ec_timet ts;
   osal_get_monotonic_time(&ts);
   return ts;
}

void osal_time_diff(ec_timet *start, ec_timet *end, ec_timet *diff)
{
   osal_timespecsub(end, start, diff);
}

void osal_timer_start(osal_timert *self, uint32 timeout_usec)
{
   ec_timet start;
   ec_timet timeout;
   osal_get_monotonic_time(&start);
   osal_timespec_from_usec(timeout_usec, &timeout);
   osal_timespecadd(&start, &timeout, &self->stop_time);
}

boolean osal_timer_is_expired(osal_timert *self)
{
   ec_timet now;
   osal_get_monotonic_time(&now);
   return osal_timespeccmp(&now, &self->stop_time, >=);
}

int osal_usleep(uint32 usec)
{
   TickType_t ticks = usec / (1000000 / configTICK_RATE_HZ);
   vTaskDelay(ticks);
   return 0;
}

int osal_monotonic_sleep(ec_timet *ts)
{
   ec_timet now;
   osal_get_monotonic_time(&now);
   if (osal_timespeccmp(&now, ts, >=))
      return 0;
   ec_timet diff;
   osal_time_diff(&now, ts, &diff);
   return osal_usleep(diff.tv_sec * 1000000 + diff.tv_nsec / 1000);
}

void *osal_malloc(size_t size)
{
   return pvPortMalloc(size);
}

void osal_free(void *ptr)
{
   vPortFree(ptr);
}

int osal_thread_create(void *thandle, int stacksize, void *func, void *param)
{
   TaskHandle_t *task = (TaskHandle_t *)thandle;
   BaseType_t ret = xTaskCreate((TaskFunction_t)func, "soem", stacksize / sizeof(StackType_t), param, tskIDLE_PRIORITY + 1, task);
   return ret == pdPASS;
}

int osal_thread_create_rt(void *thandle, int stacksize, void *func, void *param)
{
   TaskHandle_t *task = (TaskHandle_t *)thandle;
   BaseType_t ret = xTaskCreate((TaskFunction_t)func, "soem_rt", stacksize / sizeof(StackType_t), param, configMAX_PRIORITIES - 1, task);
   return ret == pdPASS;
}

void *osal_mutex_create(void)
{
   return xSemaphoreCreateMutex();
}

void osal_mutex_destroy(void *mutex)
{
   vSemaphoreDelete((SemaphoreHandle_t)mutex);
}

void osal_mutex_lock(void *mutex)
{
   xSemaphoreTake((SemaphoreHandle_t)mutex, portMAX_DELAY);
}

void osal_mutex_unlock(void *mutex)
{
   xSemaphoreGive((SemaphoreHandle_t)mutex);
}
