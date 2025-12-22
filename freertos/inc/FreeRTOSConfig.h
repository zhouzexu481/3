/*
 * FreeRTOS V202212.01
 * Copyright (C) 2020 Amazon.com, Inc. or its affiliates.  All Rights Reserved.
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy of
 * this software and associated documentation files (the "Software"), to deal in
 * the Software without restriction, including without limitation the rights to
 * use, copy, modify, merge, publish, distribute, sublicense, and/or sell copies of
 * the Software, and to permit persons to whom the Software is furnished to do so,
 * subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in all
 * copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY, FITNESS
 * FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR
 * COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER
 * IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN
 * CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.
 *
 * https://www.FreeRTOS.org
 * https://github.com/FreeRTOS
 *
 */

#ifndef FREERTOS_CONFIG_H
#define FREERTOS_CONFIG_H

/* 头文件 */
#include <stdio.h>  // 引入printf函数声明，用于断言信息打印
extern uint32_t SystemCoreClock;  // 声明CPU核心时钟变量，由硬件初始化代码定义
/* 外部变量声明：用于统计运行时间的高频计数器 */
extern volatile uint32_t ulHighFrequencyTimerTicks;
/* 配置宏：初始化统计定时器（此处将计数器清零） */
#define portCONFIGURE_TIMER_FOR_RUN_TIME_STATS()  ( ulHighFrequencyTimerTicks = 0 )
/* 获取宏：返回当前统计计数器的值 */
#define portGET_RUN_TIME_COUNTER_VALUE()          ( ulHighFrequencyTimerTicks )

/* 基础配置项 */
#define configUSE_PREEMPTION                            1                       /* 1: 抢占式调度器, 0: 协程式调度器, 无默认需定义 */
#define configUSE_PORT_OPTIMISED_TASK_SELECTION         1                       /* 1: 使用硬件计算下一个要运行的任务(效率更高), 0: 使用软件算法计算, 默认: 0 */
#define configUSE_TICKLESS_IDLE                         0                       /* 1: 使能tickless低功耗模式(关闭SysTick节省功耗), 0: 保持SysTick持续运行, 默认: 0 */
#define configCPU_CLOCK_HZ                              SystemCoreClock         /* 定义CPU主频, 单位: Hz, 此处引用外部声明的SystemCoreClock变量, 无默认需定义 */
#define configTICK_RATE_HZ                              1000                    /* 定义系统时钟节拍频率(1ms/ tick), 单位: Hz, 无默认需定义 */
#define configMAX_PRIORITIES                            5                       /* 定义最大优先级数(最大优先级=5-1=4), 从默认32减少到5以节省内存, 无默认需定义 */
#define configMINIMAL_STACK_SIZE                        128                      /* 定义空闲任务的栈空间大小, 单位: Word(如32位CPU则为256字节),无默认需定义 */
#define configMAX_TASK_NAME_LEN                         8                       /* 定义任务名最大字符数, 从默认16减少到8以节省内存, 默认: 16 */
#define configUSE_TRACE_FACILITY                        1                       /* 1: 使能可视化跟踪调试功能, 0: 禁用以节省内存, 默认: 0 */
#define configUSE_16_BIT_TICKS                          0                       /* 1: 系统时钟节拍计数器为16位(最大计时65535 tick), 0: 32位(支持更长计时), 无默认需定义 */
#define configIDLE_SHOULD_YIELD                         1                       /* 1: 抢占式调度下,同优先级任务可抢占空闲任务, 0: 空闲任务优先, 默认: 1 */
#define configUSE_TASK_NOTIFICATIONS                    1                       /* 1: 使能任务间直接消息传递(替代信号量/事件标志组), 0: 禁用, 默认: 1 */
#define configTASK_NOTIFICATION_ARRAY_ENTRIES           1                       /* 定义任务通知数组大小(每个任务可接收1个独立通知), 默认: 1 */
#define configUSE_MUTEXES                               0                       /* 1: 使能互斥信号量(解决优先级反转), 0: 禁用(当前应用无需), 默认: 0 */
#define configUSE_RECURSIVE_MUTEXES                     0                       /* 1: 使能递归互斥信号量(同一任务可多次获取), 0: 禁用, 默认: 0 */
#define configUSE_COUNTING_SEMAPHORES                   0                       /* 1: 使能计数信号量(如资源计数), 0: 禁用(当前应用无需), 默认: 0 */
#define configQUEUE_REGISTRY_SIZE                       0                       /* 定义可注册的信号量/队列个数(用于调试), 0: 禁用以节省内存, 默认: 0 */
#define configUSE_QUEUE_SETS                            0                       /* 1: 使能队列集(监听多个队列/信号量), 0: 禁用(当前应用无需), 默认: 0 */
#define configUSE_TIME_SLICING                          1                       /* 1: 使能时间片调度(同优先级任务轮流执行), 0: 禁用, 默认: 1 */
#define configUSE_NEWLIB_REENTRANT                      0                       /* 1: 任务创建时分配Newlib重入结构体(支持多任务调用标准库), 0: 禁用, 默认: 0 */
#define configENABLE_BACKWARD_COMPATIBILITY             0                       /* 1: 兼容FreeRTOS老版本API, 0: 禁用(使用新版API), 默认: 1 */
#define configNUM_THREAD_LOCAL_STORAGE_POINTERS         0                       /* 定义线程本地存储指针个数(任务私有数据), 0: 禁用以节省内存, 默认: 0 */
#define configSTACK_DEPTH_TYPE                          uint16_t                /* 定义任务堆栈深度的数据类型(支持最大65535 Word栈), 默认: uint16_t */
#define configMESSAGE_BUFFER_LENGTH_TYPE                size_t                  /* 定义消息缓冲区消息长度的数据类型(适配不同CPU位数), 默认: size_t */

/* 内存分配相关定义 */
#define configSUPPORT_STATIC_ALLOCATION                 0                       /* 1: 支持静态内存分配(栈/堆由用户定义), 0: 禁用(当前用动态分配), 默认: 0 */
#define configSUPPORT_DYNAMIC_ALLOCATION                1                       /* 1: 支持动态内存分配(FreeRTOS管理堆), 0: 禁用, 默认: 1 */
#define configAPPLICATION_ALLOCATED_HEAP                0                       /* 1: 用户手动分配FreeRTOS堆(ucHeap数组), 0: 使用系统默认堆, 默认: 0 */
#define configSTACK_ALLOCATION_FROM_SEPARATE_HEAP       0                       /* 1: 任务栈从独立堆分配, 0: 从FreeRTOS全局堆分配, 默认: 0 */
#define configTOTAL_HEAP_SIZE                           ( ( size_t ) ( 8 * 1024 ) )    /* FreeRTOS堆总大小(8KB), 从默认17KB减少到8KB以节省内存, 无默认需定义 */

/* 钩子函数相关定义 */
#define configUSE_IDLE_HOOK                             0                       /* 1: 使能空闲任务钩子函数(如低功耗处理), 0: 禁用, 无默认需定义 */
#define configUSE_TICK_HOOK                             0                       /* 1: 使能SysTick中断钩子函数(如定时处理), 0: 禁用, 无默认需定义 */
#define configCHECK_FOR_STACK_OVERFLOW                  2                       /* 1: 栈溢出检测方法1, 2: 方法2(更严格), 0: 禁用以节省内存, 默认: 0 */
#define configUSE_MALLOC_FAILED_HOOK                    0                       /* 1: 使能内存分配失败钩子函数(如报错), 0: 禁用, 默认: 0 */
#define configUSE_DAEMON_TASK_STARTUP_HOOK              0                       /* 1: 使能定时器服务任务启动前钩子函数(初始化), 0: 禁用, 默认: 0 */

/* 运行时间和任务状态统计相关定义 */
#define configGENERATE_RUN_TIME_STATS                   1                       /* 1: 使能任务运行时间统计(需定时器支持), 0: 禁用以节省内存, 默认: 0 */
#define configUSE_STATS_FORMATTING_FUNCTIONS            1                       /* 1: 使能统计格式化函数(vTaskList等), 0: 禁用(当前无需统计), 默认: 0 */

/* 协程相关定义 */
#define configUSE_CO_ROUTINES                           0                       /* 1: 启用协程(轻量级任务), 0: 禁用(使用标准任务), 默认: 0 */
#define configMAX_CO_ROUTINE_PRIORITIES                 2                       /* 定义协程最大优先级数(最大优先级=2-1=1), configUSE_CO_ROUTINES为1时需定义, 无默认 */

/* 软件定时器相关定义 */
#define configUSE_TIMERS                                1                       /* 1: 使能软件定时器(高精度定时任务), 0: 禁用, 默认: 0 */
#define configTIMER_TASK_PRIORITY                       ( configMAX_PRIORITIES - 1 )  /* 软件定时器任务优先级(最高优先级4), configUSE_TIMERS为1时需定义, 无默认 */
#define configTIMER_QUEUE_LENGTH                        5                       /* 软件定时器命令队列长度(最多缓存5个命令), configUSE_TIMERS为1时需定义, 无默认 */
#define configTIMER_TASK_STACK_DEPTH                    ( configMINIMAL_STACK_SIZE * 2 )  /* 软件定时器任务栈大小(128 Word), configUSE_TIMERS为1时需定义, 无默认 */

/* 可选函数, 1: 使能(编译对应API), 0: 禁用(节省代码空间) */
#define INCLUDE_vTaskPrioritySet                        1                       /* 使能vTaskPrioritySet函数(设置任务优先级) */
#define INCLUDE_uxTaskPriorityGet                       1                       /* 使能uxTaskPriorityGet函数(获取任务优先级) */
#define INCLUDE_vTaskDelete                             1                       /* 使能vTaskDelete函数(删除任务) */
#define INCLUDE_vTaskCleanUpResources                   0                       /* 禁用vTaskCleanUpResources函数(任务删除时资源清理, 无需) */
#define INCLUDE_vTaskSuspend                            1                       /* 使能vTaskSuspend函数(挂起任务) */
#define INCLUDE_xResumeFromISR                          1                       /* 使能xResumeFromISR函数(中断中恢复挂起任务) */
#define INCLUDE_vTaskDelayUntil                         1                       /* 使能vTaskDelayUntil函数(绝对延时, 精确周期任务) */
#define INCLUDE_vTaskDelay                              1                       /* 使能vTaskDelay函数(相对延时) */
#define INCLUDE_xTaskGetSchedulerState                  0                       /* 禁用xTaskGetSchedulerState函数(获取调度器状态, 无需) */
#define INCLUDE_xTaskGetCurrentTaskHandle               1                       /* 使能xTaskGetCurrentTaskHandle函数(获取当前任务句柄) */
#define INCLUDE_uxTaskGetStackHighWaterMark             1                       /* 禁用uxTaskGetStackHighWaterMark函数(检测栈剩余最小值, 无需) */
#define INCLUDE_xTaskGetIdleTaskHandle                  0                       /* 禁用xTaskGetIdleTaskHandle函数(获取空闲任务句柄, 无需) */
#define INCLUDE_eTaskGetState                           0                       /* 禁用eTaskGetState函数(获取任务状态, 无需) */
#define INCLUDE_xEventGroupSetBitFromISR                0                       /* 禁用xEventGroupSetBitFromISR函数(中断中设置事件位, 无需) */
#define INCLUDE_xTimerPendFunctionCall                  0                       /* 禁用xTimerPendFunctionCall函数(定时器服务任务执行函数, 无需) */
#define INCLUDE_xTaskAbortDelay                         0                       /* 禁用xTaskAbortDelay函数(中断任务延时, 无需) */
#define INCLUDE_xTaskGetHandle                          1                       /* 禁用xTaskGetHandle函数(通过任务名获取句柄, 无需) */

/* 中断嵌套行为配置 */
#ifdef __NVIC_PRIO_BITS
    #define configPRIO_BITS __NVIC_PRIO_BITS  /* 引用CMSIS定义的NVIC优先级位数(如STM32为4位) */
#else
    #define configPRIO_BITS 4                  /* 未定义时默认4位优先级(16级优先级), 无默认需定义 */
#endif

#define configLIBRARY_LOWEST_INTERRUPT_PRIORITY         15                  /* 库层面中断最低优先级(15级, 优先级最低), 默认: 15 */
#define configLIBRARY_MAX_SYSCALL_INTERRUPT_PRIORITY    5                  /* 库层面FreeRTOS可管理的最高中断优先级(11级及以下可调用FreeRTOS API), 默认: 5 */
#define configKERNEL_INTERRUPT_PRIORITY                 ( configLIBRARY_LOWEST_INTERRUPT_PRIORITY << (8 - configPRIO_BITS) )  /* 内核层面最低中断优先级(如4位优先级时为0xF0) */
#define configMAX_SYSCALL_INTERRUPT_PRIORITY            ( configLIBRARY_MAX_SYSCALL_INTERRUPT_PRIORITY << (8 - configPRIO_BITS) )  /* 内核层面可调用API的最高中断优先级(如4位优先级时为0xB0) */
#define configMAX_API_CALL_INTERRUPT_PRIORITY           configMAX_SYSCALL_INTERRUPT_PRIORITY  /* 别名定义, 统一中断API调用优先级限制 */

/* FreeRTOS中断服务函数相关定义 */
#define xPortPendSVHandler                              PendSV_Handler  /* 将FreeRTOS PendSV中断处理函数映射到硬件定义的PendSV_Handler */
#define vPortSVCHandler                                 SVC_Handler     /* 将FreeRTOS SVC中断处理函数映射到硬件定义的SVC_Handler */

/* 断言配置 - 调试用, 检测配置/代码错误 */
#define configASSERT( x ) if( ( x ) == 0 ) { printf("Assertion failed: %s, line %d\n", __FILE__, __LINE__); while(1); }  /* 断言失败时打印文件和行号, 并死循环 */

/* FreeRTOS MPU 相关配置 (内存保护单元, 当前禁用) */
//#define configINCLUDE_APPLICATION_DEFINED_PRIVILEGED_FUNCTIONS 0  /* 禁用应用定义特权函数 */
//#define configTOTAL_MPU_REGIONS                                8  /* MPU内存区域数量 */
//#define configTEX_S_C_B_FLASH                                  0x07UL  /* Flash内存属性配置 */
//#define configTEX_S_C_B_SRAM                                   0x07UL  /* SRAM内存属性配置 */
//#define configENFORCE_SYSTEM_CALLS_FROM_KERNEL_ONLY            1  /* 强制仅内核调用系统函数 */
//#define configALLOW_UNPRIVILEGED_CRITICAL_SECTIONS             1  /* 允许非特权任务进入临界区 */

/* ARMv8-M 安全扩展配置 (当前禁用) */
//#define secureconfigMAX_SECURE_CONTEXTS         5  /* ARMv8-M安全上下文数量 */

#endif
