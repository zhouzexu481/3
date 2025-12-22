#ifndef __MALLOC_H
#define __MALLOC_H

/* 引入标准库以支持 uint8_t, uint32_t 等类型 */
#include <stdint.h>
#include <stddef.h> 

/* * 注意：如果你原本的工程中有 sys.h 且必须使用，
 * 可以取消下面这行的注释，并注释掉上面的 stdint.h 
 */
// #include "sys.h"

/* 宏定义 */
#define SRAMIN     0    /* 内部内存池 */
#define SRAMEX     1    /* 外部内存池 (如有外扩SRAM可使用) */
#define SRAMBANK   2    /* 定义支持的SRAM块数 */

/* 内存管理表类型 */
#define MT_TYPE    uint16_t

/* * 内存参数设定
 * MEM1: STM32F103 内部 SRAM
 */
#define MEM1_BLOCK_SIZE         32                              /* 内存块大小为32字节 */
#define MEM1_MAX_SIZE           2 * 1024                       /* 最大管理内存 2K */
#define MEM1_ALLOC_TABLE_SIZE   MEM1_MAX_SIZE/MEM1_BLOCK_SIZE   /* 内存表大小 */

/* * MEM2: 外扩 SRAM (如果没有外扩内存，保持最小配置即可)
 */
#define MEM2_BLOCK_SIZE         32                              
#define MEM2_MAX_SIZE           1 * 32                          /* 设为最小值 */
#define MEM2_ALLOC_TABLE_SIZE   MEM2_MAX_SIZE/MEM2_BLOCK_SIZE   

/* 定义 NULL */
#ifndef NULL
#define NULL 0
#endif

/* 内存管理控制器结构体 */
struct _m_mallco_dev
{
    void (*init)(uint8_t);      /* 初始化 */
    uint16_t (*perused)(uint8_t);   /* 内存使用率 */
    uint8_t *membase[SRAMBANK];     /* 内存池 */
    MT_TYPE *memmap[SRAMBANK];      /* 内存管理状态表 */
    uint8_t  memrdy[SRAMBANK];      /* 内存管理是否就绪 */
};

/* 变量外部声明 */
extern struct _m_mallco_dev mallco_dev; 

/* 函数外部声明 */
void my_mem_init(uint8_t memx);                     /* 初始化 */
uint16_t my_mem_perused(uint8_t memx);              /* 使用率 */
void my_memset(void *s, uint8_t c, uint32_t count); /* 设置内存 */
void my_memcpy(void *des, void *src, uint32_t n);   /* 拷贝内存 */

void myfree(uint8_t memx, void *ptr);               /* 释放 */
void *mymalloc(uint8_t memx, uint32_t size);        /* 分配 */
void *myrealloc(uint8_t memx, void *ptr, uint32_t size); /* 重新分配 */

#endif
