/** @file bsp_Uart.h @brief 以串口 ID 隔离 HAL 句柄和 DMA 实现的 BSP 接口。 */
#ifndef BSP_UART_H
#define BSP_UART_H
#include "bsp_platform.h"
#define BSP_UART_IMU_BAUD_RATE 921600U /**< 已标定 IMU 速率。 */
#define BSP_UART_VT13_BAUD_RATE 921600U /**< 已标定遥控速率。 */
#define BSP_UART_TX_WAIT_MS 50U /**< 发送同步等待上限。 */
#define UART_TX_BUF_SIZE 256U /**< 每口调试发送缓冲。 */
typedef enum
{
    UART_ID_USART1 = 0, /**< IMU。 */
    UART_ID_USART3,    /**< VT13。 */
    UART_ID_USART6,    /**< 裁判。 */
    UART_ID_Num        /**< 串口数量。 */
} UART_ID;
typedef void (*UART_RxCallback_t)(uint16_t size);
typedef void (*UART_ErrCallback_t)(void);
/**
 * @brief 在中断内处理本次 DMA 接收字节。
 * @param data 本次接收数据；NULL 表示出错，应丢弃协议半帧。
 * @param size 本次有效长度；出错时为 0。
 * @param current_tick 事件发生时的毫秒时间。
 * @note 及时返回，不等待；DMA 的重启由 BSP 完成。
 */
typedef void (*UART_RxEventCallback_t)(const uint8_t *data, uint16_t size, uint32_t current_tick);
/**
 * @brief 启动由 BSP 自动重启的 DMA 事件接收，与旧式回调二选一。
 * @param id 串口编号。
 * @param data 调用者持有的接收缓冲，生命周期覆盖接收期。
 * @param size 缓冲容量，单位字节。
 * @param callback 字节事件回调。
 * @return BSP_RESULT_OK：启动成功；BSP_RESULT_ERROR：参数、重复占用或 DMA 启动失败。
 * @note 在启动阶段配置；错误时通知 callback(NULL, 0, tick) 并重启接收。
 */
int8_t BSP_UART_ReceiveEvents(UART_ID id, uint8_t *data, uint16_t size, UART_RxEventCallback_t callback);
/** @brief 板级速率和发送同步初始化。@param 无。@return BSP_RESULT_OK 或 ERROR。 */
int8_t BSP_Uart_Init(void);
/** @brief 注册接收回调。@param id 串口。@param callback 回调。 */
void BSP_UART_RegisterRxCallback(UART_ID id, UART_RxCallback_t callback);
/** @brief 注册错误回调。@param id 串口。@param callback 回调。 */
void BSP_UART_RegisterErrorCallback(UART_ID id, UART_ErrCallback_t callback);
/** @brief 启动普通 DMA+IDLE 接收，屏蔽半满事件。@param id 串口。@param data 缓冲。@param size 容量。@return BSP 状态。 */
int8_t BSP_UART_Receive(UART_ID id, uint8_t *data, uint16_t size);
/** @brief 接收错误后清标志并重启 DMA。@param id 串口。@param data 缓冲。@param size 容量。@return BSP 状态。 */
int8_t BSP_UART_RestartReceive(UART_ID id, uint8_t *data, uint16_t size);
/** @brief DMA 发送，缓冲需保持到完成。@param id 串口。@param data 数据。@param size 长度。@return BSP 状态。 */
int8_t BSP_UART_Send_DMA(UART_ID id, uint8_t *data, uint16_t size);
/** @brief 使用每口独立缓冲打印。@param id 串口。@param format 格式。@param ... 参数。@return 实际长度或 -1。 */
int BSP_UART_Printf(UART_ID id, const char *format, ...);
#endif /* BSP_UART_H */
