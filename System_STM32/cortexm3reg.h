



#ifndef _CORTEXM3REG_H_
#define _CORTEXM3REG_H_


#include "system_stm32.h"




#define SYSTICK_CTRL                    (*(volatile u32*)0xe000e010)
#define SYSTICK_LOAD                    (*(volatile u32*)0xe000e014)
#define SYSTICK_VAL                     (*(volatile u32*)0xe000e018)
#define SYSTICK_CALIB                   (*(volatile u32*)0xe000e01c)


#define NVIC_ISER                      ( (volatile u32*)0xe000e100)
#define NVIC_ICER                      ( (volatile u32*)0xe000e200)
#define NVIC_ISPR                      ( (volatile u32*)0xe000e300)
#define NVIC_ICPR                      ( (volatile u32*)0xe000e400)
#define NVIC_IABR                      ( (volatile u32*)0xe000e500)
#define NVIC_IP                        ( (volatile u8 *)0xe000e700)
//#define NVIC_STIR                      ( (volatile u32*)0xe000ed18) 




#define SCB_CPUID                     (*(volatile u32*)0xe000ed00)
#define SCB_ICSR                      (*(volatile u32*)0xe000ed04)
#define SCB_VTOR                      (*(volatile u32*)0xe000ed08)
#define SCB_AIRCR                     (*(volatile u32*)0xe000ed0c)
#define SCB_SCR                       (*(volatile u32*)0xe000ed10)
#define SCB_CCR                       (*(volatile u32*)0xe000ed14)
#define SCB_SHP                       ( (volatile u32*)0xe000ed18)  //12
#define SCB_SHCSR                     (*(volatile u32*)0xe000ed48)
#define SCB_CFSR                      (*(volatile u32*)0xe000ed4c)
#define SCB_HFSR                      (*(volatile u32*)0xe000ed50)
#define SCB_DFSR                      (*(volatile u32*)0xe000ed54)
#define SCB_MMFAR                     (*(volatile u32*)0xe000ed58)
#define SCB_BFAR                      (*(volatile u32*)0xe000ed5c)
#define SCB_AFSR                      (*(volatile u32*)0xe000ed60)
#define SCB_PFR1                      (*(volatile u32*)0xe000ed64)
#define SCB_PFR2                      (*(volatile u32*)0xe000ed68)
#define SCB_DFR                       (*(volatile u32*)0xe000ed6c)
#define SCB_ADR                       (*(volatile u32*)0xe000ed70)
#define SCB_MMFR                      (*(volatile u32*)0xe000ed74)//4
#define SCB_ISAR                      (*(volatile u32*)0xe000ed84)//5
#define SCB_RESERVED0                 (*(volatile u32*)0xe000ed98)//5
#define SCB_CPACR                     (*(volatile u32*)0xe000edac)
	
/*
typedef struct
{
	volatile u32 INTENABLE[8];
			 u32 RESERVED0[24];
	volatile u32 INTDISABLE[8];
			 u32 RESERVED1[24];
	volatile u32 SETPEND[8];
	         u32 RESERVED2[24];
	volatile u32 CLRPEND[8];
	         u32 RESERVED3[24];
	volatile u32 ACTIVFLAG[8];
	         u32 RESERVED4[56];
	volatile u8  PRIORITY[240];
	         u32 RESERVED5[644];
}NVIC_Type;
#define NVIC_BASE                      ((u32)0xe000e100)
#define NVIC                           ((NVIC_Type *)NVIC_BASE)
*/
/*
typedef struct
{
	volatile u32 CPUID;                   //
	volatile u32 ICSR;                    //
	volatile u32 VTOR;                    //
	volatile u32 AIRCR;                   //
	volatile u32 SCR;                     //
	volatile u32 CCR;                     //
	volatile u32 SHP[12];                 //
	volatile u32 SHCSR;                   //
	volatile u32 CFSR;                    //
	volatile u32 HFSR;                    //
	volatile u32 DFSR;                    //
	volatile u32 MMFAR;                   //
	volatile u32 BFAR;                    //
	volatile u32 AFSR;                    //
	volatile u32 PFR[2];                  //
	volatile u32 DFR;                     //
	volatile u32 ADR;                     //
	volatile u32 MMFR[4];                 //
	volatile u32 ISAR[5];                 //
	volatile u32 RESERVED0[5];
	volatile u32 CPACR;  
}SCB_Type;
#define SCB_BASE                       ((u32)0xe000ed00)
#define SCB                            ((SCB_Type *)SCB_BASE)
*/


#endif

