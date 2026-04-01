#ifndef __BSP_LED_H
#define __BSP_LED_H

#include "stm32f10x.h"

/* LED 编号定义 */
typedef enum
{
    BSP_LED_PA0 = 0,
    BSP_LED_PA1,
    BSP_LED_PA5,
    BSP_LED_COUNT
} BSP_LedId_t;

/* 初始化 PA0、PA1、PA5 对应的 LED 引脚 */
void BSP_Led_Init(void);
/* 关闭所有已注册的 LED */
void BSP_Led_AllOff(void);
/* 控制指定 LED 的亮灭，is_on=1 表示点亮，is_on=0 表示熄灭 */
void BSP_Led_Write(BSP_LedId_t led, uint8_t is_on);
/* 翻转指定 LED 的当前输出状态 */
void BSP_Led_Toggle(BSP_LedId_t led);
/* 读取指定 LED 当前的输出状态，返回 1 表示点亮 */
uint8_t BSP_Led_Read(BSP_LedId_t led);

#endif
