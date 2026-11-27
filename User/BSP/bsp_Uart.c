/** @file bsp_Uart.c @brief UART HAL/DMA/FreeRTOS 同步只在 BSP 内实现。 */
#include "bsp_Uart.h"
#include "usart.h"
#include "FreeRTOS.h"
#include "semphr.h"
#include "task.h"
#include <stdarg.h>
#include <stdio.h>
static uint8_t uart_tx_buf[UART_ID_Num][UART_TX_BUF_SIZE];
static SemaphoreHandle_t uart_tx_mutex;
static SemaphoreHandle_t uart_tx_done[UART_ID_Num];
static UART_RxCallback_t rx_callbacks[UART_ID_Num];
static UART_ErrCallback_t error_callbacks[UART_ID_Num];
typedef struct
{
    uint8_t *data;                    /**< 调用者持有的 DMA 缓冲。 */
    uint16_t capacity;                /**< DMA 缓冲容量。 */
    UART_RxEventCallback_t callback;  /**< 完成/错误事件处理器。 */
} UART_EventReceiver_t;
static UART_EventReceiver_t uart_event_receivers[UART_ID_Num];
static UART_HandleTypeDef *BSP_UART_Handle(UART_ID id)
{
    if (id == UART_ID_USART1) return &huart1;
    if (id == UART_ID_USART3) return &huart3;
    if (id == UART_ID_USART6) return &huart6;
    return NULL;
}
static UART_ID BSP_UART_Id(const UART_HandleTypeDef *handle)
{
    if (handle == &huart1) return UART_ID_USART1;
    if (handle == &huart3) return UART_ID_USART3;
    if (handle == &huart6) return UART_ID_USART6;
    return UART_ID_Num;
}
int8_t BSP_Uart_Init(void)
{
    uint32_t index;
    if (huart1.Init.BaudRate != BSP_UART_IMU_BAUD_RATE)
    {
        huart1.Init.BaudRate = BSP_UART_IMU_BAUD_RATE;
        if (HAL_UART_Init(&huart1) != HAL_OK) return BSP_RESULT_ERROR;
    }
    if (huart3.Init.BaudRate != BSP_UART_VT13_BAUD_RATE)
    {
        huart3.Init.BaudRate = BSP_UART_VT13_BAUD_RATE;
        if (HAL_UART_Init(&huart3) != HAL_OK) return BSP_RESULT_ERROR;
    }
    if (uart_tx_mutex == NULL) uart_tx_mutex = xSemaphoreCreateMutex();
    if (uart_tx_mutex == NULL) return BSP_RESULT_ERROR;
    for (index = 0; index < UART_ID_Num; ++index)
    {
        if (uart_tx_done[index] != NULL) continue;
        uart_tx_done[index] = xSemaphoreCreateBinary();
        if (uart_tx_done[index] == NULL || xSemaphoreGive(uart_tx_done[index]) != pdTRUE)
            return BSP_RESULT_ERROR;
    }
    return BSP_RESULT_OK;
}
void BSP_UART_RegisterRxCallback(UART_ID id, UART_RxCallback_t callback)
{
    if (BSP_UART_Handle(id) != NULL) rx_callbacks[id] = callback;
}
void BSP_UART_RegisterErrorCallback(UART_ID id, UART_ErrCallback_t callback)
{
    if (BSP_UART_Handle(id) != NULL) error_callbacks[id] = callback;
}
int8_t BSP_UART_Receive(UART_ID id, uint8_t *data, uint16_t size)
{
    UART_HandleTypeDef *handle = BSP_UART_Handle(id);
    if (handle == NULL || data == NULL || size == 0U) return BSP_RESULT_ERROR;
    if (HAL_UARTEx_ReceiveToIdle_DMA(handle, data, size) != HAL_OK) return BSP_RESULT_ERROR;
    __HAL_DMA_DISABLE_IT(handle->hdmarx, DMA_IT_HT);
    return BSP_RESULT_OK;
}
int8_t BSP_UART_ReceiveEvents(UART_ID id, uint8_t *data, uint16_t size, UART_RxEventCallback_t callback)
{
    UART_EventReceiver_t *receiver;
    if (BSP_UART_Handle(id) == NULL || data == NULL || size == 0U || callback == NULL)
        return BSP_RESULT_ERROR;
    receiver = &uart_event_receivers[id];
    if (receiver->callback != NULL || rx_callbacks[id] != NULL || error_callbacks[id] != NULL)
        return BSP_RESULT_ERROR;
    receiver->data = data;
    receiver->capacity = size;
    receiver->callback = callback;
    if (BSP_UART_Receive(id, data, size) != BSP_RESULT_OK)
    {
        receiver->callback = NULL;
        receiver->data = NULL;
        receiver->capacity = 0U;
        return BSP_RESULT_ERROR;
    }
    return BSP_RESULT_OK;
}
int8_t BSP_UART_RestartReceive(UART_ID id, uint8_t *data, uint16_t size)
{
    UART_HandleTypeDef *handle = BSP_UART_Handle(id);
    if (handle == NULL) return BSP_RESULT_ERROR;
    (void)HAL_UART_DMAStop(handle);
    __HAL_UART_CLEAR_OREFLAG(handle);
    return BSP_UART_Receive(id, data, size);
}
int8_t BSP_UART_Send_DMA(UART_ID id, uint8_t *data, uint16_t size)
{
    UART_HandleTypeDef *handle = BSP_UART_Handle(id);
    if (handle == NULL || data == NULL || size == 0U || uart_tx_done[id] == NULL) return BSP_RESULT_ERROR;
    if (xSemaphoreTake(uart_tx_done[id], pdMS_TO_TICKS(BSP_UART_TX_WAIT_MS)) != pdTRUE) return BSP_RESULT_ERROR;
    if (HAL_UART_Transmit_DMA(handle, data, size) != HAL_OK)
    {
        xSemaphoreGive(uart_tx_done[id]);
        return BSP_RESULT_ERROR;
    }
    return BSP_RESULT_OK;
}
int BSP_UART_Printf(UART_ID id, const char *format, ...)
{
    UART_HandleTypeDef *handle = BSP_UART_Handle(id);
    int length;
    va_list arguments;
    if (handle == NULL || format == NULL || uart_tx_mutex == NULL || uart_tx_done[id] == NULL) return -1;
    if (xSemaphoreTake(uart_tx_mutex, pdMS_TO_TICKS(BSP_UART_TX_WAIT_MS)) != pdTRUE) return -1;
    if (xSemaphoreTake(uart_tx_done[id], pdMS_TO_TICKS(BSP_UART_TX_WAIT_MS)) != pdTRUE)
    {
        xSemaphoreGive(uart_tx_mutex);
        return -1;
    }
    va_start(arguments, format);
    length = vsnprintf((char *)uart_tx_buf[id], UART_TX_BUF_SIZE, format, arguments);
    va_end(arguments);
    if (length >= (int)UART_TX_BUF_SIZE) length = (int)UART_TX_BUF_SIZE - 1;
    if (length <= 0 || HAL_UART_Transmit_DMA(handle, uart_tx_buf[id], (uint16_t)length) != HAL_OK)
    {
        xSemaphoreGive(uart_tx_done[id]);
        if (length > 0) length = -1;
    }
    xSemaphoreGive(uart_tx_mutex);
    return length;
}
void HAL_UART_TxCpltCallback(UART_HandleTypeDef *handle)
{
    UART_ID id = BSP_UART_Id(handle);
    BaseType_t woken = pdFALSE;
    if (id >= UART_ID_Num || uart_tx_done[id] == NULL) return;
    (void)xSemaphoreGiveFromISR(uart_tx_done[id], &woken);
    portYIELD_FROM_ISR(woken);
}
void HAL_UARTEx_RxEventCallback(UART_HandleTypeDef *handle, uint16_t size)
{
    UART_ID id = BSP_UART_Id(handle);
    UART_EventReceiver_t *receiver;
    uint32_t received_at = HAL_GetTick();
    if (id >= UART_ID_Num) return;
    receiver = &uart_event_receivers[id];
    if (receiver->callback != NULL)
    {
        if (size != 0U && size <= receiver->capacity)
            receiver->callback(receiver->data, size, received_at);
        else
            receiver->callback(NULL, 0U, received_at);
        if (BSP_UART_Receive(id, receiver->data, receiver->capacity) != BSP_RESULT_OK)
            receiver->callback(NULL, 0U, received_at);
    }
    else if (rx_callbacks[id] != NULL) rx_callbacks[id](size);
}
void HAL_UART_ErrorCallback(UART_HandleTypeDef *handle)
{
    UART_ID id = BSP_UART_Id(handle);
    UART_EventReceiver_t *receiver;
    if (id >= UART_ID_Num) return;
    receiver = &uart_event_receivers[id];
    if (receiver->callback != NULL)
    {
        receiver->callback(NULL, 0U, HAL_GetTick());
        (void)BSP_UART_RestartReceive(id, receiver->data, receiver->capacity);
    }
    else if (error_callbacks[id] != NULL) error_callbacks[id]();
}
