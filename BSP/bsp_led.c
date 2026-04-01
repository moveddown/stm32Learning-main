#include "bsp.h"

/* LED 编号到 GPIO 端口的映射表 */
static GPIO_TypeDef *const g_led_ports[BSP_LED_COUNT] =
{
    GPIOA,
    GPIOA,
    GPIOA
};

/* LED 编号到 GPIO 引脚的映射表 */
static const uint16_t g_led_pins[BSP_LED_COUNT] =
{
    GPIO_Pin_0,
    GPIO_Pin_1,
    GPIO_Pin_5
};

/* 判断 LED 编号是否在合法范围内 */
static uint8_t BSP_Led_IsValid(BSP_LedId_t led)
{
    return (led < BSP_LED_COUNT) ? 1U : 0U;
}

/* 初始化 PA0、PA1、PA5 为推挽输出 */
void BSP_Led_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;

    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);

    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0 | GPIO_Pin_1 | GPIO_Pin_5;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_Init(GPIOA, &GPIO_InitStructure);
}

/* 统一关闭所有 LED，避免上电后状态不确定 */
void BSP_Led_AllOff(void)
{
    BSP_Led_Write(BSP_LED_PA0, 0U);
    BSP_Led_Write(BSP_LED_PA1, 0U);
    BSP_Led_Write(BSP_LED_PA5, 0U);
}

/* 写入指定 LED 的输出电平 */
void BSP_Led_Write(BSP_LedId_t led, uint8_t is_on)
{
    if (BSP_Led_IsValid(led) == 0U)
    {
        return;
    }

    GPIO_WriteBit(g_led_ports[led], g_led_pins[led], (is_on != 0U) ? Bit_SET : Bit_RESET);
}

/* 通过读取当前状态实现 LED 翻转 */
void BSP_Led_Toggle(BSP_LedId_t led)
{
    if (BSP_Led_IsValid(led) == 0U)
    {
        return;
    }

    BSP_Led_Write(led, (BSP_Led_Read(led) == 0U) ? 1U : 0U);
}

/* 读取 LED 当前输出电平，便于任务层查询状态 */
uint8_t BSP_Led_Read(BSP_LedId_t led)
{
    if (BSP_Led_IsValid(led) == 0U)
    {
        return 0U;
    }

    return (GPIO_ReadOutputDataBit(g_led_ports[led], g_led_pins[led]) == Bit_SET) ? 1U : 0U;
}
