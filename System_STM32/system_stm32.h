



#ifndef _SYSTEM_STM32_H_
#define _SYSTEM_STM32_H_



typedef unsigned char u8;
typedef unsigned short int u16;
typedef unsigned long u32;

typedef volatile unsigned char vu8;
typedef volatile unsigned short int vu16;
typedef volatile unsigned long vu32;
typedef volatile signed long vs32;


typedef union
{
	u32 DWORD;
	struct
	{
		u16 WORD0;
		u16 WORD1;
	}WORDS;
	struct
	{
		u8 BYTE0;
		u8 BYTE1;
		u8 BYTE2;
		u8 BYTE3;
	}BYTES;
}DWORD_BYTES;


typedef union
{
	u16 WORD;
	struct
	{
		u8 BYTE0;
		u8 BYTE1;
	}BYTES;
}WORD_BYTES;


typedef enum
{
	OFF = 0,
	ON = 1,
}STATUS_Type;


typedef enum
{
	us=1,
	ms=1000,
	sce=1000000,
}DELAY_Type;


typedef enum
{
	GPIO_A=0,
	GPIO_B=1,
	GPIO_C=2,
	GPIO_D=3,
	GPIO_E=4,
	GPIO_F=5,
	GPIO_G=6,
}GPIOx_Type;


typedef enum
{
	FTIR=1,//下降沿触发
	RTIR=2,//上升沿触发
	RFTIR=3,//双边沿触发
}TRIM_Type;//外部中断触发模式


#define INT_Group 2//中断分组编号


extern void MyDelay(u16 val,DELAY_Type msorus);//延时函数
extern void System_Init(void);//系统初始化函数
extern void Interrupt_Group(void);//中断分组，一般只需执行一次
extern void Interrupt_Priority(u8 channel,u8 q,u8 x);//中断优先级设置
extern void Ex_Interrupt_Config(GPIOx_Type GPIOx,u8 BITx,TRIM_Type TRIM);//外部中断配置

#endif

