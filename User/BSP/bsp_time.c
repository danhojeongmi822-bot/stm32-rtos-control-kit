/**
 * @file    bsp_time.c
 * @brief   时间服务层 - 提供高精度微秒计数器
 * @note    使用 TIM2 定时器，1us 计数精度
 */

#include "bsp_time.h"
#include "tim.h"

extern TIM_HandleTypeDef htim2;

/* ======== 内部变量 ======== */
static volatile uint32_t overflow_count = 0;  /* 溢出计数器 */
static volatile uint64_t total_us = 0;        /* 总微秒数 */

/**
 * @brief  初始化时间服务
 * @note   启动 TIM2 定时器，开启溢出中断
 */
int8_t BSP_Time_Init(void)
{
    overflow_count = 0;
    total_us = 0;

    /* 启动定时器，开启溢出中断 */
    return (HAL_TIM_Base_Start_IT(&htim2) == HAL_OK) ? BSP_RESULT_OK : BSP_RESULT_ERROR;
}

/**
 * @brief  定时器溢出中断回调
 * @note   TIM2 是 32 位定时器，每约 71.5 分钟溢出一次
 */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{

  if (htim->Instance == TIM4)
  {
    HAL_IncTick();
  }
    if (htim->Instance == TIM2)
    {
        overflow_count++;
    }
}

/**
 * @brief  获取当前微秒时间戳（32位）
 * @return 当前时间（微秒），约 71.5 分钟溢出
 */
uint32_t BSP_Time_GetUs(void)
{
    return __HAL_TIM_GET_COUNTER(&htim2);
}

/**
 * @brief  获取当前微秒时间戳（64位）
 * @return 当前时间（微秒），永不溢出
 * @note   结合溢出计数器和当前计数器值，提供 64 位精度
 */
uint64_t BSP_Time_GetUs64(void)
{
    uint32_t counter;
    uint32_t overflow;

    /* 读取溢出计数器和计数器值 */
    do {
        overflow = overflow_count;
        counter = __HAL_TIM_GET_COUNTER(&htim2);
    } while (overflow != overflow_count);  /* 防止读取过程中发生溢出 */

    return ((uint64_t)overflow << BSP_TIME_COUNTER_BITS) | counter;
}

uint32_t BSP_Time_GetMs(void)
{
    return HAL_GetTick();
}
