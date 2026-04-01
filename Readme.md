# 工程目录说明

├── BSP/         板级驱动包（核心自定义硬件驱动） 如 bsp_led.c/h、bsp_key.c/h、bsp_uart.c/h、bsp_i2c.c/h等 ，bsp.h（统一管理引脚宏、硬件参数）
├── Library/     STM32 官方外设固件库文件
├── Listings/    编译器自动生成的调试文件  编译生成的 .lst 汇编文件、.map 内存映射文件
├── Objects/     编译中间文件 + 烧录输出文件
├── Start/       芯片启动与系统时钟初始化  启动文件（.s 汇编）、系统时钟初始化文件（system_stm32xx.c）
├── User/        主程序与应用逻辑  main.c 主函数、中断服务函数、app.c/h、task.c/h 等自定义模块
├── Docs/        项目参考资料
└── AI_Prompts/  AI 结构化沉淀文档  用于记录项目基线、资料索引、引脚/外设速查、常用函数入口等，供后续 AI 先读


