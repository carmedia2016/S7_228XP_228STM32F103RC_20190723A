#ifndef _UART_PROCESS_H_
#define _UART_PROCESS_H_

#include "public.h"	
#include "uart.h"
#include "stm32flash.h"

extern void UartProcess(void);

extern u16 DataAddrAdjust(u16 AddrInput);
extern u16 BitAddrAdjust(u16 AddrInput);
#endif

