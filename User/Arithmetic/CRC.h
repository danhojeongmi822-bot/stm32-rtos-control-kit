/**
 * @file    CRC.h
 * @brief   通用 CRC8/CRC16 查表校验算法
 *
 * 本模块只提供纯算法能力，不依赖 HAL、BSP 或具体协议结构。
 * 协议层应自行决定初值、帧格式以及 CRC 字节存放顺序。
 */

#ifndef CRC_H
#define CRC_H

#include <stdint.h>

/* ======== 公共接口 ======== */

/**
 * @brief  计算 CRC8 校验值
 * @param  data  待校验数据
 * @param  len   数据长度
 * @param  init  CRC8 初值
 * @return CRC8 校验值；参数非法时返回 0
 */
uint8_t CRC8_Calc(const uint8_t *data, uint32_t len, uint8_t init);

/**
 * @brief  校验末尾携带 CRC8 的数据块
 * @param  data  待校验数据，最后 1 字节为接收 CRC8
 * @param  len   数据总长度
 * @param  init  CRC8 初值
 * @return 1 表示通过，0 表示失败
 */
uint8_t CRC8_Verify(const uint8_t *data, uint32_t len, uint8_t init);

/**
 * @brief  计算 CRC16 校验值
 * @param  data  待校验数据
 * @param  len   数据长度
 * @param  init  CRC16 初值
 * @return CRC16 校验值；参数非法时返回 0
 */
uint16_t CRC16_Calc(const uint8_t *data, uint32_t len, uint16_t init);

/**
 * @brief  校验末尾携带 little-endian CRC16 的数据块
 * @param  data  待校验数据，最后 2 字节为低字节在前的接收 CRC16
 * @param  len   数据总长度
 * @param  init  CRC16 初值
 * @return 1 表示通过，0 表示失败
 */
uint8_t CRC16_VerifyLE(const uint8_t *data, uint32_t len, uint16_t init);

#endif /* CRC_H */
