#include "app.h"
#include "task.h"

/* 调用任务层初始化 */
void App_Init(void)
{
    Task_Init();
}

/* 仅负责调度任务层主循环 */
void App_Run(void)
{
    while (1)
    {
        Task_Process();
    }
}
