/**
 * @file    slope.c
 * @brief   线性斜坡规划器实现
 *
 * 设计思路：
 *   - 每次调用最多变化 max_a * dt
 *   - 对称加减速（加速和减速速度相同）
 *   - 速度限制保护
 */

#include "slope.h"

/* ================================================================== */
/*  公开 API                                                            */
/* ================================================================== */

void Slope_Init(Slope_t *slope, float max_a, float max_v, float dt)
{
    /* 参数保护：确保值为正值 */
    slope->max_a = (max_a > 0.0f) ? max_a : SLOPE_MAX_A_DEFAULT;
    slope->max_v = (max_v > 0.0f) ? max_v : 3000.0f;
    slope->dt    = (dt > 0.0f) ? dt : SLOPE_DT_DEFAULT;
    slope->v     = 0.0f;
}

void Slope_Reset(Slope_t *slope)
{
    slope->v = 0.0f;
}

float Slope_Calc(Slope_t *slope, float target)
{
    /* 计算速度差值 */
    float speed_diff = target - slope->v;

    /* 计算本次允许的最大变化量 */
    float max_change = slope->max_a * slope->dt;

    /* 应用加速度限制 */
    float allowed_diff;
    if (speed_diff > 0.0f) {
        /* 加速：正值，限制在 max_change 以内 */
        allowed_diff = (speed_diff > max_change) ? max_change : speed_diff;
    } else {
        /* 减速：负值，限制在 -max_change 以内 */
        allowed_diff = (speed_diff < -max_change) ? -max_change : speed_diff;
    }

    /* 更新当前速度 */
    slope->v += allowed_diff;

    /* 应用速度限制 */
    if (slope->v > slope->max_v) slope->v = slope->max_v;
    if (slope->v < -slope->max_v) slope->v = -slope->max_v;

    return slope->v;
}

void Slope_SetDirect(Slope_t *slope, float value)
{
    slope->v = value;
}
