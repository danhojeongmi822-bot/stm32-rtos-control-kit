/** @file driver_sync.c @brief Short critical sections for shared state. */
#include "driver_sync.h"
#include "cmsis_compiler.h"
#include <stdint.h>
#include <string.h>

void Driver_CopyState(void *destination, const void *source, size_t size)
{
    uint32_t saved_mask;
    if (destination == NULL || source == NULL || size == 0U) return;
    saved_mask = __get_PRIMASK();
    __disable_irq();
    memcpy(destination, source, size);
    __set_PRIMASK(saved_mask);
}
