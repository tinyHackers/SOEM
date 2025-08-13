/*
 * This software is dual-licensed under GPLv3 and a commercial
 * license. See the file LICENSE.md distributed with this software for
 * full license information.
 */

#ifndef _osal_defs_
#define _osal_defs_

#ifdef __cplusplus
extern "C" {
#endif

#ifdef EC_DEBUG
#include <stdio.h>
#define EC_PRINT printf
#else
#define EC_PRINT(...) do { } while(0)
#endif

#ifndef OSAL_PACKED
#define OSAL_PACKED_BEGIN
#define OSAL_PACKED __attribute__((__packed__))
#define OSAL_PACKED_END
#endif

#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"

/* FreeRTOS does not provide struct timespec so define our own */
typedef struct
{
   int32_t tv_sec;
   int32_t tv_nsec;
} ec_timet;

typedef SemaphoreHandle_t osal_mutext;
#define OSAL_THREAD_HANDLE  TaskHandle_t *
#define OSAL_THREAD_FUNC    void
#define OSAL_THREAD_FUNC_RT void

#ifdef __cplusplus
}
#endif

#endif
