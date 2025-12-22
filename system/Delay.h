#ifndef __DELAY_H
#define __DELAY_H

#include "stm32f10x.h"

/* 函数声明 */
void SysTick_Init(uint16_t sysclk); // 初始化，传入72
void Delay_us(uint32_t xus);        // 微秒延时
void Delay_ms(uint32_t xms);        // 毫秒延时
void Delay_s(uint32_t xs);          // 秒延时

#endif
