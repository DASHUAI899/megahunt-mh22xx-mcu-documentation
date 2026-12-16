# SPI_DMA_Receive

本工程使用 SPI1 从机模式，通过 DMA 接收外部 SPI 主机发送的数据。数据帧由 CS 信号界定：CS 拉低表示一帧开始，CS 拉高表示一帧结束。

## 引脚

| 信号 | 引脚 | 配置 |
|---|---|---|
| CS/NSS | PA4 | 硬件 NSS 输入，同时用于轮询帧边界 |
| SCK | PA5 | SPI 时钟输入 |
| MISO | PA6 | SPI 从机输出 |
| MOSI | PA7 | SPI 数据输入 |

SPI 数据格式为 8 位、MSB first、CPOL=High、CPHA=2Edge。SPI1 RX 请求连接 DMA1_Channel2。

## 接收流程

1. 系统初始化时钟、延时模块、USART1 和 SPI1。
2. 主循环调用 `SPI_DMA_ReceivePacket()` 等待一帧数据。
3. 函数清空 `SPI_RX_BUFF`，重新配置 DMA1_Channel2，设置数据方向为 `SPI1->DR` 到内存，并清除 DMA 状态标志。
4. DMA 在等待 CS 的同时提前使能，这样 CS 拉低后主机发出的第一个时钟就能被捕获。
5. 程序等待 PA4 变低，进入当前帧；随后持续等待 PA4 变高。SPI 主机应在整个发送期间保持 CS 为低电平。
6. CS 变高后等待 SPI 总线空闲，关闭 DMA，并读取 DMA 剩余传输计数。实际接收长度计算为：

   `接收长度 = 256 - DMA_GetCurrDataCounter(DMA1_Channel2)`

7. 如果长度不为 0，程序通过 USART1 打印接收字节数和十六进制数据，然后继续等待下一帧。

## 数据长度限制

接收缓冲区大小为 256 字节，支持 1～256 字节的不定长帧。若一帧达到 256 字节，DMA 传输完成标志会提前出现，函数仍会以 256 字节作为本帧长度。

主机发送时应满足以下时序：

```text
CS = 1（空闲）
CS = 0
发送 1～256 字节 SPI 数据
CS = 1
```

当前实现使用轮询方式检测 CS 和 DMA 状态，没有配置 CS 中断，也没有接收超时保护。
