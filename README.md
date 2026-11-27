# STM32 RTOS Control Kit

从团队 STM32F407 / FreeRTOS 机器人固件中拆出的通用嵌入式组件。这个作品集仓库展示如何把外设收发、共享状态同步和控制算法分开，使纯 C 算法无需开发板即可回归测试。

Reusable embedded-C modules extracted from a team's STM32F407 / FreeRTOS robotics firmware. The host build exercises the control algorithms without target hardware; the board support code is provided separately.

## 技术亮点

| 模块 | 实现 |
| --- | --- |
| [`User/BSP`](User/BSP) | 用逻辑串口编号隔离 HAL 句柄，使用 UART Receive-to-IDLE DMA 分发接收事件，使用 FreeRTOS 信号量协调 DMA 发送；另含硬件时基与 PWM 封装。 |
| [`User/Driver`](User/Driver) | 以短临界区复制中断与任务共享的状态，完成后恢复进入前的中断掩码。 |
| [`User/Arithmetic`](User/Arithmetic) | 纯 C 的 PID、线性斜坡和 CRC-8/CRC-16。PID 含输出与积分限幅，斜坡限制每周期变化量。 |
| [`tests`](tests) | 在主机验证 CRC 固定向量与坏帧拒绝、PID 限幅与复位、斜坡限速与方向切换。 |

## 运行测试

准备 CMake 3.16+ 和 C 编译器，在仓库根目录运行：

```sh
cmake -S . -B build
cmake --build build --config Debug
cd build
ctest -C Debug --output-on-failure
```

主机测试只编译 `User/Arithmetic`。BSP 和共享状态辅助代码需要目标工程提供 STM32 HAL、CMSIS、FreeRTOS 和 CubeMX 生成的板级配置，不在主机测试覆盖范围内。此仓库不包含完整固件或目标板工程。

## 简历项目描述

> STM32F407 / FreeRTOS 嵌入式控制固件（团队项目）：按板级外设、共享状态和纯算法分层；使用 UART DMA 与 FreeRTOS 信号量实现异步收发，并用 CMake/CTest 对 PID、斜坡和 CRC 建立无硬件回归测试。

## 许可

仓库用于公开展示。尚未指定开源许可证，请勿将公开访问视为对复制、修改或再分发的授权。
