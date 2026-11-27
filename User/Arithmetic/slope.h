/**
 * @file    slope.h
 * @brief   线性斜坡规划器 —— 将阶跃信号平滑为线性加减速过渡
 *
 * 用于底盘速度平滑：键盘/鼠标阶跃输入 → 平滑线性加减速过渡
 * 建议以 1ms 恒定周期调用 Slope_Calc()
 */

#ifndef SLOPE_H
#define SLOPE_H

#include <stdint.h>
#include <math.h>

/* ================================================================== */
/*  可调参数宏定义                                                      */
/* ================================================================== */

#define SLOPE_MAX_A_DEFAULT    3000.0f     /* 默认最大加速度 */
#define SLOPE_DT_DEFAULT       0.001f      /* 默认运行周期 (1ms) */

/* ================================================================== */
/*  数据结构                                                            */
/* ================================================================== */

typedef struct {
    float v;            /**< 当前输出速度 (Velocity) */
    float max_a;        /**< 物理极限：最大加速度限制 */
    float max_v;        /**< 物理极限：最大速度限制 */
    float dt;           /**< 运行周期 (如 1ms = 0.001f) */
} Slope_t;

/* ================================================================== */
/*  公开 API                                                            */
/* ================================================================== */

/**
 * @brief  初始化线性斜坡规划器
 * @param  slope   规划器实例指针
 * @param  max_a   最大加速度限制 (正值)
 * @param  max_v   最大速度限制 (正值)
 * @param  dt      运行周期 (如 1ms = 0.001f)
 */
void Slope_Init(Slope_t *slope, float max_a, float max_v, float dt);

/**
 * @brief  重置斜坡规划器输出为 0
 * @param  slope  规划器实例指针
 */
void Slope_Reset(Slope_t *slope);

/**
 * @brief  线性斜坡计算核心函数 (建议以 1ms 恒定周期调用)
 *
 * 线性加减速：每次调用最多变化 max_a * dt
 *
 * @param  slope   规划器实例指针
 * @param  target  目标速度 (如键盘按下时的满速)
 * @return 平滑后的过渡速度
 */
float Slope_Calc(Slope_t *slope, float target);

/**
 * @brief  直接设置输出值 (跳过斜坡，立即到达)
 * @param  slope   规划器实例指针
 * @param  value   目标输出值
 */
void Slope_SetDirect(Slope_t *slope, float value);

#endif /* SLOPE_H */
