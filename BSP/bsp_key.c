#include "bsp.h"

/* 按键编号到 GPIO 端口的映射表 */
static GPIO_TypeDef *const g_key_ports[BSP_KEY_COUNT] =
{
    GPIOB
};

/* 按键编号到 GPIO 引脚的映射表 */
static const uint16_t g_key_pins[BSP_KEY_COUNT] =
{
    GPIO_Pin_0
};

/* 判断按键编号是否在合法范围内 */
static uint8_t BSP_Key_IsValid(BSP_KeyId_t key)
{
    return (key < BSP_KEY_COUNT) ? 1U : 0U;
}

/* 初始化 PB0 为下拉输入，默认未按下时为低电平 */
void BSP_Key_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;

    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);

    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPD;
    GPIO_Init(GPIOB, &GPIO_InitStructure);
}

/* 返回按键当前输入电平，任务层按“高电平为按下”理解 */
uint8_t BSP_Key_IsPressed(BSP_KeyId_t key)
{
    if (BSP_Key_IsValid(key) == 0U)
    {
        return 0U;
    }

    return (GPIO_ReadInputDataBit(g_key_ports[key], g_key_pins[key]) == Bit_SET) ? 1U : 0U;
}
