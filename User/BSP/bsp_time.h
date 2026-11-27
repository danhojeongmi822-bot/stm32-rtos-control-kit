/** @file bsp_time.h @brief 不向上暴露 TIM/HAL 句柄的硬件时间接口。 */
#ifndef BSP_TIME_H
#define BSP_TIME_H
#include "bsp_platform.h"

/* ======== 硬件计数参数 ======== */
#define BSP_TIME_COUNTER_BITS 32U /**< TIM2 原生计数位宽。 */
/** @brief 启动 TIM2 微秒时基。@param 无。@return BSP_RESULT_OK 或 ERROR。 */
int8_t BSP_Time_Init(void);
/** @brief 读取 HAL 毫秒时间。@param 无。@return 毫秒，允许自然回绕。 */
uint32_t BSP_Time_GetMs(void);
/** @brief 读取 32 位微秒计数。@param 无。@return 微秒。 */
uint32_t BSP_Time_GetUs(void);
/** @brief 读取扩展微秒计数。@param 无。@return 微秒。 */
uint64_t BSP_Time_GetUs64(void);
#endif /* BSP_TIME_H */
