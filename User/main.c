#include "stm32f10x.h"
#include "Delay.h"
#include "OLED.h"
#include "serial.h"
#include "Key.h"
#include "LED.h"
#include "freertos_demo.h"
#include "FreeRTOS.h"
#include "task.h"

int main(void)
{
    // FreeRTOS 必须使用 NVIC 分组 4
    // 必须在所有硬件初始化之前调用
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_4);
	SysTick_Init(72);       /* 滴答定时器初始化，带中断 */
    // 硬件初始化
    OLED_Init();
    Serial_Init();
    Key_Init();
    LED_Init();
	
    // 进入FreeRTOS任务调度（该函数不会返回）
    freertos_demo();
    
    while(1)
    {
        // 程序不应该运行到这里
    }
}


/* 栈溢出钩子函数
 * 当 FreeRTOS 检测到任务栈溢出时，会自动调用此函数
 * xTask: 溢出任务的句柄
 * pcTaskName: 溢出任务的名字
 */
void vApplicationStackOverflowHook(TaskHandle_t xTask, char *pcTaskName)
{
    // 1. 打印溢出信息（如果串口已初始化）
    Serial_Printf("严重错误: 任务栈溢出!!!\r\n");
    Serial_Printf("溢出任务: %s\r\n", pcTaskName);
    
    // 2. 亮红灯警示（如果有 LED）
    // LED1_ON(); 
    
    // 3. 进入死循环，卡死在这里等待调试
    while(1)
    {
    }
}
