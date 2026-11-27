/**
 * @file    bsp_pwm.h
 * @brief   通用 PWM 板级支持接口
 */

#ifndef BSP_PWM_H
#define BSP_PWM_H

#include <stdint.h>

/* ======== 可调参数宏 ======== */

#define BSP_PWM_TIM4_CH3_MAX_PERIOD_TICKS  65536U  /**< TIM4 为 16 位定时器，周期计数最大值。 */

/* ======== 类型定义 ======== */

/**
 * @brief  PWM 操作结果
 */
typedef enum
{
    BSP_PWM_RESULT_OK = 0U,             /**< 操作成功。 */
    BSP_PWM_RESULT_INVALID_PARAM,       /**< PWM 描述或参数无效。 */
    BSP_PWM_RESULT_INVALID_PERIOD,      /**< 周期计数值超出定时器范围。 */
    BSP_PWM_RESULT_INVALID_PULSE,       /**< 高电平计数值大于周期计数值。 */
    BSP_PWM_RESULT_HAL_ERROR            /**< HAL 启停 PWM 通道失败。 */
} BSP_PWM_Result_e;

/**
 * @brief  已由 CubeMX 配置完成的 PWM 输出描述
 */
typedef struct BSP_PWMDescriptor BSP_PWM_t;

/* ======== 全局实例 ======== */

extern const BSP_PWM_t bsp_pwm_tim4_ch3;

/* ======== 公共接口 ======== */

/**
 * @brief  启动指定 PWM 输出通道。
 * @param  pwm  指向有效 PWM 输出描述的指针。
 * @return PWM 操作结果。
 */
BSP_PWM_Result_e BSP_PWM_Start(const BSP_PWM_t *pwm);

/**
 * @brief  设置指定 PWM 输出的完整周期和高电平计数值。
 * @param  pwm           指向有效 PWM 输出描述的指针。
 * @param  period_ticks  一个完整 PWM 周期的计数值，必须大于 0。
 * @param  pulse_ticks   PWM 高电平的计数值，不能大于周期计数值。
 * @return PWM 操作结果。
 */
BSP_PWM_Result_e BSP_PWM_SetPeriodPulse(const BSP_PWM_t *pwm,
                                        uint32_t period_ticks,
                                        uint32_t pulse_ticks);

/**
 * @brief  停止指定 PWM 输出通道并使输出失效。
 * @param  pwm  指向有效 PWM 输出描述的指针。
 * @return PWM 操作结果。
 */
BSP_PWM_Result_e BSP_PWM_Stop(const BSP_PWM_t *pwm);

#endif /* BSP_PWM_H */
