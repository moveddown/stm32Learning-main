#ifndef __BSP_TICK_H
#define __BSP_TICK_H

#include "stm32f10x.h"

/* 非阻塞软件延时状态 */
typedef struct
{
    /* 延时对象是否正在运行 */
    uint8_t active;
    /* 延时开始时的系统节拍值 */
    uint32_t start_tick;
    /* 目标延时时长，单位 ms */
    uint32_t duration_ms;
} BSP_SoftDelay_t;

/* 初始化 SysTick 心跳，tick_hz 表示节拍频率 */
uint8_t BSP_Tick_Init(uint32_t tick_hz);
/* 在 SysTick 中断中累加系统节拍 */
void BSP_Tick_Inc(void);
/* 获取当前系统节拍值，单位 ms */
uint32_t BSP_Tick_Get(void);
/* 判断某个周期是否到期，到期后自动刷新 last_tick */
uint8_t BSP_Tick_IsElapsed(uint32_t *last_tick, uint32_t period_ms);
/* 启动一个非阻塞软件延时 */
void BSP_DelayStart(BSP_SoftDelay_t *delay, uint32_t duration_ms);
/* 判断一个非阻塞软件延时是否结束 */
uint8_t BSP_DelayIsElapsed(BSP_SoftDelay_t *delay);

#endif
