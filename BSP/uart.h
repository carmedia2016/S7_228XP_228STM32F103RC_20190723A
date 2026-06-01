

#ifndef _UART_H_
#define _UART_H_

#include "public.h"	

#define  APB1CLK      36000000  //APB1外设时钟频率
#define  APB2CLK      72000000  //APB2外设时钟频率
//#define  BAUD1     9600      //波特率1 
//#define  BAUD2     19200     //波特率2 

extern void USART1_Init(void);

#endif

