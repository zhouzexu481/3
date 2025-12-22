#include "malloc.h"

/* * 内存池与管理表定义
 * 根据编译器版本选择不同的对齐和段定义方式
 */

#if !(__ARMCC_VERSION >= 6010050)   /* AC5 编译器 */

    /* 内存池(64字节对齐) */
    static __align(64) uint8_t mem1base[MEM1_MAX_SIZE];                                     /* 内部SRAM内存池 */
    static __align(64) uint8_t mem2base[MEM2_MAX_SIZE] __attribute__((at(0X68000000)));     /* 外扩SRAM内存池 */
    /* 内存管理表 */
    static MT_TYPE mem1mapbase[MEM1_ALLOC_TABLE_SIZE];                                      /* 内部SRAM内存池MAP */
    static MT_TYPE mem2mapbase[MEM2_ALLOC_TABLE_SIZE] __attribute__((at(0X68000000 + MEM2_MAX_SIZE))); /* 外扩SRAM内存池MAP */

#else   /* AC6 编译器 */

    /* 内存池(64字节对齐) */
    static __ALIGNED(64) uint8_t mem1base[MEM1_MAX_SIZE];                                               /* 内部SRAM内存池 */
    static __ALIGNED(64) uint8_t mem2base[MEM2_MAX_SIZE] __attribute__((section(".bss.ARM.__at_0X68000000"))); /* 外扩SRAM内存池 */
    /* 内存管理表 */
    static MT_TYPE mem1mapbase[MEM1_ALLOC_TABLE_SIZE];                                                  /* 内部SRAM内存池MAP */
    static MT_TYPE mem2mapbase[MEM2_ALLOC_TABLE_SIZE] __attribute__((section(".bss.ARM.__at_0X680F0C00")));  /* 外扩SRAM内存池MAP */

#endif

/* 内存管理参数 */
const uint32_t memtblsize[SRAMBANK] = {MEM1_ALLOC_TABLE_SIZE, MEM2_ALLOC_TABLE_SIZE};   /* 内存表大小 */
const uint32_t memblksize[SRAMBANK] = {MEM1_BLOCK_SIZE, MEM2_BLOCK_SIZE};               /* 内存分块大小 */
const uint32_t memsize[SRAMBANK]    = {MEM1_MAX_SIZE, MEM2_MAX_SIZE};                   /* 内存池大小 */

/* 内存管理控制器 */
struct _m_mallco_dev mallco_dev =
{
    my_mem_init,            /* 内存初始化 */
    my_mem_perused,         /* 内存使用率 */
    mem1base, mem2base,     /* 内存池 */
    mem1mapbase, mem2mapbase,/* 内存管理状态表 */
    0, 0,                   /* 内存管理未就绪 */
};

/* 复制内存 */
void my_memcpy(void *des, void *src, uint32_t n)
{  
    uint8_t *xdes = des;
    uint8_t *xsrc = src;
    while(n--) *xdes++ = *xsrc++;
}

/* 设置内存 */
void my_memset(void *s, uint8_t c, uint32_t count)
{
    uint8_t *xs = s;
    while(count--) *xs ++= c;
}

/* 内存管理初始化 */
void my_mem_init(uint8_t memx)
{
    uint8_t mttsize = sizeof(MT_TYPE);  
    my_memset(mallco_dev.memmap[memx], 0, memtblsize[memx]*mttsize); /* 内存状态表数据清零 */
    mallco_dev.memrdy[memx] = 1;    /* 内存管理初始化OK */
}

/* 获取内存使用率 */
uint16_t my_mem_perused(uint8_t memx)
{
    uint32_t used = 0;
    uint32_t i;
    for(i=0; i<memtblsize[memx]; i++)
    {
        if(mallco_dev.memmap[memx][i]) used++;
    }
    return (used*100)/(memtblsize[memx]);
}

/* 内存分配(内部调用) */
static uint32_t my_mem_malloc(uint8_t memx, uint32_t size)
{
    signed long offset=0;
    uint32_t nmemb;     /* 需要的内存块数 */
    uint32_t cmemb=0;   /* 连续空内存块数 */
    uint32_t i;

    if(!mallco_dev.memrdy[memx]) mallco_dev.init(memx); /* 未初始化,先执行初始化 */
    if(size==0) return 0XFFFFFFFF;  /* 不需要分配 */

    nmemb = size/memblksize[memx];  /* 获取需要分配的连续内存块数 */
    if(size % memblksize[memx]) nmemb++;

    /* 从后往前搜索 */
    for(offset=memtblsize[memx]-1; offset>=0; offset--) 
    {
        if(!mallco_dev.memmap[memx][offset]) cmemb++; /* 空闲 */
        else cmemb=0;   /* 非空闲，重新计数 */

        if(cmemb==nmemb) /* 找到了连续nmemb个空内存块 */
        {
            for(i=0; i<nmemb; i++)
            {
                mallco_dev.memmap[memx][offset+i] = nmemb; /* 标注内存块非空 */
            }
            return (offset*memblksize[memx]); /* 返回偏移地址 */
        }
    }
    return 0XFFFFFFFF; /* 未找到 */
}

/* 释放内存(内部调用) */
static uint8_t my_mem_free(uint8_t memx, uint32_t offset)
{
    int i;
    int index;
    int nmemb;

    if(!mallco_dev.memrdy[memx])
    {
        mallco_dev.init(memx);
        return 1;
    }

    if(offset < memsize[memx])
    {
        index = offset / memblksize[memx];      /* 偏移所在内存块号码 */
        nmemb = mallco_dev.memmap[memx][index]; /* 内存块数量 */
        for(i=0; i<nmemb; i++)
        {
            mallco_dev.memmap[memx][index+i] = 0;
        }
        return 0;
    }
    else return 2; /* 偏移超区 */
}

/* 分配内存(外部调用) */
void *mymalloc(uint8_t memx, uint32_t size)
{
    uint32_t offset;
    offset = my_mem_malloc(memx, size);
    if(offset == 0XFFFFFFFF) return NULL;
    else return (void*)((uint32_t)mallco_dev.membase[memx] + offset);
}

/* 释放内存(外部调用) */
void myfree(uint8_t memx, void *ptr)
{
    uint32_t offset;
    if(ptr == NULL) return;
    offset = (uint32_t)ptr - (uint32_t)mallco_dev.membase[memx];
    my_mem_free(memx, offset);
}

/* 重新分配内存(外部调用) */
void *myrealloc(uint8_t memx, void *ptr, uint32_t size)
{
    uint32_t offset;
    offset = my_mem_malloc(memx, size);
    if(offset == 0XFFFFFFFF) return NULL;
    else
    {
        my_memcpy((void*)((uint32_t)mallco_dev.membase[memx]+offset), ptr, size);
        myfree(memx, ptr);
        return (void*)((uint32_t)mallco_dev.membase[memx]+offset);
    }
}
