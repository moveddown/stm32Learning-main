#include "bsp.h"

/* 1 ms 系统心跳计数器 */
static volatile uint32_t g_bsp_tick_ms;

/* 初始化 SysTick，构建全局时间基准 */
uint8_t BSP_Tick_Init(uint32_t tick_hz)
{
    if (tick_hz == 0U)
    {
        return 0U;
    }

    g_bsp_tick_ms = 0U;
    SystemCoreClockUpdate();
    return (SysTick_Config(SystemCoreClock / tick_hz) == 0U) ? 1U : 0U;
}

/* 在中断中递增全局节拍 */
void BSP_Tick_Inc(void)
{
    g_bsp_tick_ms++;
}

/* 返回当前系统节拍 */
uint32_t BSP_Tick_Get(void)
{
    return g_bsp_tick_ms;
}

/* 基于时间差判断周期是否到期，适合主循环轮询任务 */
uint8_t BSP_Tick_IsElapsed(uint32_t *last_tick, uint32_t period_ms)
{
    uint32_t now = BSP_Tick_Get();

    if ((uint32_t)(now - *last_tick) >= period_ms)
    {
        *last_tick = now;
        return 1U;
    }

    return 0U;
}

/* 记录延时起点和目标时长，供后续非阻塞查询 */
void BSP_DelayStart(BSP_SoftDelay_t *delay, uint32_t duration_ms)
{
    delay->active = 1U;
    delay->start_tick = BSP_Tick_Get();
    delay->duration_ms = duration_ms;
}

/* 通过比较当前节拍和起始节拍判断延时是否结束 */
uint8_t BSP_DelayIsElapsed(BSP_SoftDelay_t *delay)
{
    if ((delay->active != 0U) &&
        ((uint32_t)(BSP_Tick_Get() - delay->start_tick) >= delay->duration_ms))
    {
        delay->active = 0U;
        return 1U;
    }

    return 0U;
}
