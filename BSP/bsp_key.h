#ifndef __BSP_KEY_H
#define __BSP_KEY_H

#include "stm32f10x.h"

/* 按键编号定义 */
typedef enum
{
    BSP_KEY_PB0 = 0,
    BSP_KEY_COUNT
} BSP_KeyId_t;

/* 初始化 PB0 按键输入 */
void BSP_Key_Init(void);
/* 读取指定按键是否按下，返回 1 表示按下 */
uint8_t BSP_Key_IsPressed(BSP_KeyId_t key);

#endif
