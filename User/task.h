#ifndef __TASK_H
#define __TASK_H

/* 初始化任务层使用的模块与任务状态 */
void Task_Init(void);
/* 主循环中持续调用的任务处理入口 */
void Task_Process(void);

#endif

