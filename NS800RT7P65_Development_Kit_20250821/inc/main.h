/*
 * NS800RT7P65 主程序头文件
 * 基于NS800RT7P65X-SDK-Beta-v0.1.0
 */

#ifndef MAIN_H
#define MAIN_H

#include "stdint.h"
#include "stdbool.h"
#include "stdio.h"
#include "math.h"

// 系统定义
#define BOARD_Init()    do { /* 板级初始化 */ } while(0)
#define Delay_ms(ms)     do { /* 简单延时 */ for(volatile uint32_t i=0; i<ms*1000; i++); } while(0)

#endif // MAIN_H