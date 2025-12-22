#include "Delay.h"
#include "stm32f10x.h"
#include "FreeRTOS.h"
#include "task.h"

/* * 适用于 FreeRTOS 的延时函数
 * 利用 SysTick 的计数值进行微秒级阻塞延时
 * 不会破坏 FreeRTOS 的系统滴答
 */

static uint16_t g_fac_us = 0;   /* us延时倍乘数 */

/* FreeRTOS 的心跳处理函数声明 */
extern void xPortSysTickHandler(void);

/**
 * @brief  初始化延迟函数
 * @param  sysclk: 系统时钟频率, 单位MHz (STM32F103C8T6通常为72)
 * @retval None
 */
void SysTick_Init(uint16_t sysclk)
{
    uint32_t reload;

    SysTick->CTRL &= ~(1 << 2);     /* 选择时钟源: 外部时钟源 (HCLK/8) */
    
    g_fac_us = sysclk / 8;          /* 比如72MHz，g_fac_us=9，即9个tick代表1us */
    
    /* 计算重装载值
     * 假设 configTICK_RATE_HZ 为 1000 (1ms一个节拍)
     * reload = 72/8 * 1000000 / 1000 = 9000 
     * 即每 9000 个脉冲(1ms)产生一次中断
     */
    reload = sysclk / 8;            
    reload *= 1000000 / configTICK_RATE_HZ; 
    
    SysTick->CTRL |= 1 << 1;        /* 开启SYSTICK中断 */
    SysTick->LOAD = reload;         /* 设置重装载值 */
    SysTick->CTRL |= 1 << 0;        /* 开启SYSTICK */
}

/**
 * @brief  微秒级延时 (阻塞式，不引起任务调度)
 * @param  xus: 延时微秒数
 * @retval None
 */
void Delay_us(uint32_t xus)
{
    uint32_t ticks;
    uint32_t told, tnow, tcnt = 0;
    uint32_t reload = SysTick->LOAD;    /* 获取重装载值 */

    ticks = xus * g_fac_us;             /* 计算需要的时钟节拍数 */
    told = SysTick->VAL;                /* 获取刚进入时的计数器值 */

    while (1)
    {
        tnow = SysTick->VAL;            /* 获取当前计数器值 */
        
        if (tnow != told)
        {
            /* SysTick 是递减计数器 */
            if (tnow < told)
            {
                tcnt += told - tnow;    /* 正常情况 */
            }
            else
            {
                /* 产生溢出（从0重装载到了reload） */
                tcnt += reload - tnow + told;
            }
            
            told = tnow;

            /* 如果累计计数超过了需要的ticks，延时结束 */
            if (tcnt >= ticks)
            {
                break;
            }
        }
    }
}

/**
 * @brief  毫秒级延时
 * @param  xms: 延时毫秒数
 * @retval None
 */
void Delay_ms(uint32_t xms)
{
    while (xms--)
    {
        Delay_us(1000);
    }
}

/**
 * @brief  秒级延时
 * @param  xs: 延时秒数
 * @retval None
 */
void Delay_s(uint32_t xs)
{
    while (xs--)
    {
        Delay_ms(1000);
    }
}

/**
 * @brief  SysTick中断服务函数
 * @note   需要把 stm32f10x_it.c 中的 SysTick_Handler 删除或注释掉，否则会报错重复定义
 */
void SysTick_Handler(void)
{
    /* 如果任务调度器已经开始运行，则调用 FreeRTOS 的心跳处理 */
    if (xTaskGetSchedulerState() != taskSCHEDULER_NOT_STARTED)
    {
        xPortSysTickHandler();
		ulHighFrequencyTimerTicks++;
    }
}
