/**
 * @file    bsp_pwm.c
 * @brief   通用 PWM 板级支持实现
 */

/* ======== 头文件 ======== */

#include "tim.h"
#include "bsp_pwm.h"

/* TIM4 由 HAL 时基文件定义；本模块暂未由应用启用。 */
extern TIM_HandleTypeDef htim4;

/* ======== 内部硬件描述 ======== */
struct BSP_PWMDescriptor
{
    TIM_HandleTypeDef *timer_handle; /**< 硬件句柄仅留在 BSP 实现。 */
    uint32_t channel; /**< 定时器比较通道。 */
    uint32_t max_period_ticks; /**< 硬件计数范围。 */
};

/* ======== 全局实例 ======== */

const BSP_PWM_t bsp_pwm_tim4_ch3 =
{
    &htim4,                              /**< TIM4 句柄由 CubeMX 生成。 */
    TIM_CHANNEL_3,                       /**< PD14 对应 TIM4 通道 3。 */
    BSP_PWM_TIM4_CH3_MAX_PERIOD_TICKS    /**< TIM4 的完整周期计数上限。 */
};

/* ======== 内部函数声明 ======== */

static uint8_t BSP_PWM_IsChannelValid(uint32_t channel);
static uint8_t BSP_PWM_IsDescriptorValid(const BSP_PWM_t *pwm);

/* ======== 内部函数实现 ======== */

/**
 * @brief  判断 HAL 定时器通道标识是否为 PWM 可用通道。
 * @param  channel  HAL 定时器通道标识。
 * @return 1 表示有效，0 表示无效。
 */
static uint8_t BSP_PWM_IsChannelValid(uint32_t channel)
{
    switch (channel)
    {
        case TIM_CHANNEL_1:
        case TIM_CHANNEL_2:
        case TIM_CHANNEL_3:
        case TIM_CHANNEL_4:
            return 1U;

        default:
            return 0U;
    }
}

/**
 * @brief  检查 PWM 输出描述是否可被安全使用。
 * @param  pwm  指向待检查 PWM 输出描述的指针。
 * @return 1 表示有效，0 表示无效。
 */
static uint8_t BSP_PWM_IsDescriptorValid(const BSP_PWM_t *pwm)
{
    if ((pwm == NULL) || (pwm->timer_handle == NULL))
    {
        return 0U;
    }

    if ((pwm->max_period_ticks == 0U) ||
        (BSP_PWM_IsChannelValid(pwm->channel) == 0U))
    {
        return 0U;
    }

    return 1U;
}

/* ======== 公共接口实现 ======== */

BSP_PWM_Result_e BSP_PWM_Start(const BSP_PWM_t *pwm)
{
    if (BSP_PWM_IsDescriptorValid(pwm) == 0U)
    {
        return BSP_PWM_RESULT_INVALID_PARAM;
    }

    if (HAL_TIM_PWM_Start(pwm->timer_handle, pwm->channel) != HAL_OK)
    {
        return BSP_PWM_RESULT_HAL_ERROR;
    }

    return BSP_PWM_RESULT_OK;
}

BSP_PWM_Result_e BSP_PWM_SetPeriodPulse(const BSP_PWM_t *pwm,
                                        uint32_t period_ticks,
                                        uint32_t pulse_ticks)
{
    if (BSP_PWM_IsDescriptorValid(pwm) == 0U)
    {
        return BSP_PWM_RESULT_INVALID_PARAM;
    }

    if ((period_ticks == 0U) || (period_ticks > pwm->max_period_ticks))
    {
        return BSP_PWM_RESULT_INVALID_PERIOD;
    }

    if (pulse_ticks > period_ticks)
    {
        return BSP_PWM_RESULT_INVALID_PULSE;
    }

    /* 先关闭比较输出，避免更新 ARR 和 CCR 时产生不完整的高电平脉冲。 */
    __HAL_TIM_SET_COMPARE(pwm->timer_handle, pwm->channel, 0U);
    __HAL_TIM_SET_AUTORELOAD(pwm->timer_handle, period_ticks - 1U);
    __HAL_TIM_SET_COUNTER(pwm->timer_handle, 0U);
    __HAL_TIM_SET_COMPARE(pwm->timer_handle, pwm->channel, pulse_ticks);
    if (HAL_TIM_GenerateEvent(pwm->timer_handle, TIM_EVENTSOURCE_UPDATE) != HAL_OK)
    {
        return BSP_PWM_RESULT_HAL_ERROR;
    }

    return BSP_PWM_RESULT_OK;
}

BSP_PWM_Result_e BSP_PWM_Stop(const BSP_PWM_t *pwm)
{
    if (BSP_PWM_IsDescriptorValid(pwm) == 0U)
    {
        return BSP_PWM_RESULT_INVALID_PARAM;
    }

    __HAL_TIM_SET_COMPARE(pwm->timer_handle, pwm->channel, 0U);
    if (HAL_TIM_PWM_Stop(pwm->timer_handle, pwm->channel) != HAL_OK)
    {
        return BSP_PWM_RESULT_HAL_ERROR;
    }

    return BSP_PWM_RESULT_OK;
}
