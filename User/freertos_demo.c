#include "stm32f10x.h"                  // Device header
#include "FreeRTOS.h"                    // 必须在 task.h 之前包含
#include "task.h" 
#include "queue.h"
#include "OLED.h"
#include "Delay.h"
#include "LED.h"
#include "Key.h"
#include "serial.h"
#include "malloc.h"
#include "semphr.h"

// 函数声明
extern void *mymalloc(uint8_t memx, uint32_t size);
extern void myfree(uint8_t memx, void *ptr);
volatile uint32_t ulHighFrequencyTimerTicks = 0;

QueueHandle_t semphore_handle;

//进入低功耗前所执行的操作
void configPRE_SLEEP_PROCESSING(void)
{
	__HAL_RCC_GPIOA_CLK_DISABLE();
	__HAL_RCC_GPIOB_CLK_DISABLE();
	__HAL_RCC_GPIOC_CLK_DISABLE();
	__HAL_RCC_GPIOD_CLK_DISABLE();
	__HAL_RCC_GPIOE_CLK_DISABLE();
	__HAL_RCC_GPIOF_CLK_DISABLE();
	__HAL_RCC_GPIOG_CLK_DISABLE();
}
//退出低功耗前所执行的操作
void POST_SLEEP_PROCESSING(void)
{
	__HAL_RCC_GPIOA_CLK_ENABLE();
	__HAL_RCC_GPIOB_CLK_ENABLE();
	__HAL_RCC_GPIOC_CLK_ENABLE();
	__HAL_RCC_GPIOD_CLK_ENABLE();
	__HAL_RCC_GPIOE_CLK_ENABLE();
	__HAL_RCC_GPIOF_CLK_ENABLE();
	__HAL_RCC_GPIOG_CLK_ENABLE();
}

// 起始任务配置
// 包括: 任务句柄 任务优先级 堆栈大小 创建任务
#define START_TASK_PRIO 1                // 起始任务优先级(最低)
#define START_TASK_STACK_SIZE 128        // 128字，等于512字节(每个字4字节)
TaskHandle_t start_task_handler;         // 起始任务句柄，用于标识和操作任务
void start_task( void * pvParameters );  // 起始任务函数声明

// 任务1配置
#define TASK1_PRIO 2                     // 任务1优先级(次低)
#define TASK1_STACK_SIZE 128             // 任务1堆栈大小
TaskHandle_t task1_handler;              // 任务1句柄
void task1( void * pvParameters );       // 任务1函数声明

// 任务2配置
#define TASK2_PRIO 3                     // 任务2优先级(中)
#define TASK2_STACK_SIZE 128             // 任务2堆栈大小
TaskHandle_t task2_handler;              // 任务2句柄
void task2( void * pvParameters );       // 任务2函数声明

// 任务3配置
#define TASK3_PRIO 4                     // 任务3优先级(最高)
#define TASK3_STACK_SIZE 128             // 任务3堆栈大小
TaskHandle_t task3_handler;              // 任务3句柄
void task3( void * pvParameters );       // 任务3函数声明

// FreeRTOS例程入口函数
void freertos_demo(void)
{
	semphore_handle = xSemaphoreCreateBinary();
	if(semphore_handle != NULL)
	{
		  Serial_Printf("二值信号量创建成功! ! ! \r\n");
	}
	
    // 创建起始任务
    xTaskCreate((TaskFunction_t        )   start_task,          // 任务函数入口
                (char *                )   "start_task",        // 任务名称(调试用)
                (configSTACK_DEPTH_TYPE)   START_TASK_STACK_SIZE,// 堆栈大小
                (void *                )   NULL,                // 传递给任务的参数
                (UBaseType_t           )   START_TASK_PRIO,     // 任务优先级
                (TaskHandle_t *        )   &start_task_handler );// 任务句柄指针
    
    // 启动FreeRTOS调度器，开始任务调度
    // 注意：此函数会启动任务调度，且成功后不会返回
    vTaskStartScheduler();
}

// 起始任务函数实现
// 作用：创建其他所有任务，完成后自我销毁
void start_task(void *pvParameters )
{
    taskENTER_CRITICAL();    // 进入临界区：禁止任务切换和中断
                            // 保证任务创建过程不被打断
    
    // 创建任务1
    xTaskCreate((TaskFunction_t        )   task1,
                (char *                )   "task1",
                (configSTACK_DEPTH_TYPE)   TASK1_STACK_SIZE,
                (void *                )   NULL,
                (UBaseType_t           )   TASK1_PRIO,
                (TaskHandle_t *        )   &task1_handler );
                
    // 创建任务2
    xTaskCreate((TaskFunction_t        )   task2,
                (char *                )   "task2",
                (configSTACK_DEPTH_TYPE)   TASK2_STACK_SIZE,
                (void *                )   NULL,
                (UBaseType_t           )   TASK2_PRIO,
                (TaskHandle_t *        )   &task2_handler );
                
    // 创建任务3
    xTaskCreate((TaskFunction_t        )   task3,
                (char *                )   "task3",
                (configSTACK_DEPTH_TYPE)   TASK3_STACK_SIZE,
                (void *                )   NULL,
                (UBaseType_t           )   TASK3_PRIO,
                (TaskHandle_t *        )   &task3_handler );
    
    // 删除当前任务(起始任务)
    // 参数为NULL表示删除调用该函数的任务自身
    vTaskDelete(NULL);       
    taskEXIT_CRITICAL();     // 退出临界区(理论上不会执行到这里，因为上面已删除任务)
}

// 任务一：释放二值信号量
void task1( void * pvParameters )
{
	uint8_t KeyNum = 0;
	BaseType_t err;
	while(1)
	{
		KeyNum = Key_GetNum();
		if(KeyNum == 1)
		{
			if(semphore_handle != NULL)
			{
				err = xSemaphoreGive(semphore_handle);
				if(err == pdPASS)
				{
					Serial_Printf("信号量释放成功! ! \r\n");
				}
				else
				{
					Serial_Printf("信号量释放失败! ! \r\n");					
				}
			}
		}
         vTaskDelay(pdMS_TO_TICKS(10));
        // 延时期间，CPU会切换到其他就绪的高优先级任务运行
	}
}

// 任务二：获取二值信号量
void task2( void * pvParameters )
{
	uint32_t i = 0;
	BaseType_t err;
	while(1)
	{
		err = xSemaphoreTake(semphore_handle,1000);		//获取信号量并死等
		if(err == pdTRUE)
		{
			Serial_Printf("获取信号量成功! !\r\n");
		}
		else
		{
			Serial_Printf("已超时:%d \r\n",++i);
		}
	}
}

