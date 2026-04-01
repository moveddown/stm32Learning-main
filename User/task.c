#include "task.h"
#include "bsp.h"

/* PA0/PA1 交替闪烁任务使用的非阻塞延时对象 */
static BSP_SoftDelay_t g_blink_delay;
/* 当前交替闪烁相位，0 表示 PA0 亮，1 表示 PA1 亮 */
static uint8_t g_blink_phase;

/* 轮询 PB0，并把结果镜像到 PA5 */
static void Task_RunInputMirror(void);
/* 让 PA0 和 PA1 按固定周期来回闪烁 */
static void Task_RunAlternatingBlink(void);
/* 周期刷新 OLED 显示当前系统状态 */
static void Task_RunDisplayTask(void);

/* 初始化任务层依赖的 BSP 模块，并完成任务初始状态设置 */
void Task_Init(void)
{
    BSP_Led_Init();
    BSP_Key_Init();
    BSP_Led_AllOff();

    if (BSP_Tick_Init(1000U) == 0U)
    {
        while (1)
        {
        }
    }

    BSP_Led_Write(BSP_LED_PA0, 1U);
    g_blink_phase = 0U;
    BSP_DelayStart(&g_blink_delay, 300U);

    OLED_Init();
    OLED_Clear();
    Task_RunInputMirror();
    Task_RunDisplayTask();
}

/* 主循环任务入口，按非阻塞方式轮流执行各个任务 */
void Task_Process(void)
{
    Task_RunInputMirror();
    Task_RunAlternatingBlink();
    Task_RunDisplayTask();
}

/* 每 10 ms 读取一次 PB0，并直接控制 PA5 状态 */
static void Task_RunInputMirror(void)
{
    /* initialized 用于保证上电后立即执行一次 */
    static uint8_t initialized;
    /* last_poll_tick 记录上一次轮询的节拍值 */
    static uint32_t last_poll_tick;
    /* pb0_state 保存当前按键状态，1 表示按下 */
    uint8_t pb0_state;

    if ((initialized == 0U) || (BSP_Tick_IsElapsed(&last_poll_tick, 10U) != 0U))
    {
        initialized = 1U;
        last_poll_tick = BSP_Tick_Get();
        pb0_state = BSP_Key_IsPressed(BSP_KEY_PB0);
        BSP_Led_Write(BSP_LED_PA5, pb0_state);
    }
}

/* 基于软件延时对象实现 PA0 / PA1 交替闪烁 */
static void Task_RunAlternatingBlink(void)
{
    if (BSP_DelayIsElapsed(&g_blink_delay) != 0U)
    {
        g_blink_phase ^= 1U;

        if (g_blink_phase == 0U)
        {
            BSP_Led_Write(BSP_LED_PA0, 1U);
            BSP_Led_Write(BSP_LED_PA1, 0U);
        }
        else
        {
            BSP_Led_Write(BSP_LED_PA0, 0U);
            BSP_Led_Write(BSP_LED_PA1, 1U);
        }

        BSP_DelayStart(&g_blink_delay, 300U);
    }
}

/* 每 100 ms 刷新一次 OLED，显示输入、输出和系统节拍 */
static void Task_RunDisplayTask(void)
{
    /* initialized 用于保证初始化后立即刷新一次界面 */
    static uint8_t initialized;
    /* last_display_tick 记录上一次显示刷新的时间 */
    static uint32_t last_display_tick;
    /* pb0_state 保存当前按键状态 */
    uint8_t pb0_state;
    /* pa5_state 保存 PA5 LED 当前状态 */
    uint8_t pa5_state;
    /* pa0_state 保存 PA0 LED 当前状态 */
    uint8_t pa0_state;
    /* pa1_state 保存 PA1 LED 当前状态 */
    uint8_t pa1_state;

    if ((initialized == 0U) || (BSP_Tick_IsElapsed(&last_display_tick, 100U) != 0U))
    {
        initialized = 1U;
        last_display_tick = BSP_Tick_Get();

        pb0_state = BSP_Key_IsPressed(BSP_KEY_PB0);
        pa5_state = BSP_Led_Read(BSP_LED_PA5);
        pa0_state = BSP_Led_Read(BSP_LED_PA0);
        pa1_state = BSP_Led_Read(BSP_LED_PA1);

        OLED_ShowString(1, 1, "PB0->PA5       ");
        OLED_ShowString(2, 1, "IN:0 OUT:0     ");
        OLED_ShowChar(2, 4, (pb0_state != 0U) ? '1' : '0');
        OLED_ShowChar(2, 10, (pa5_state != 0U) ? '1' : '0');

        OLED_ShowString(3, 1, "PA0:0 PA1:0    ");
        OLED_ShowChar(3, 5, (pa0_state != 0U) ? '1' : '0');
        OLED_ShowChar(3, 11, (pa1_state != 0U) ? '1' : '0');

        OLED_ShowString(4, 1, "Tick:");
        OLED_ShowNum(4, 6, BSP_Tick_Get() % 100000U, 5);
        OLED_ShowString(4, 11, "ms   ");
    }
}
