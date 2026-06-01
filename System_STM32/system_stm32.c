




#include "stm32reg.h"
#include "system_stm32.h"

void MyDelay(u16 val,DELAY_Type msorus)
{
	u16 i=0;
	u32 temp;
	SYSTICK_LOAD=9*msorus-1;
	SYSTICK_VAL=0x000;
	SYSTICK_CTRL=0x001;
	do
	{
		do
		{
			temp=SYSTICK_CTRL;
		}while(!(temp&(1<<16))&&(temp&0x0001));
		i++;
	}while(i<val);
	SYSTICK_CTRL=0x000;
	SYSTICK_VAL=0x000;
}


void System_Reset()
{
	RCC_APB1RSTR=0x0000;
	RCC_APB2RSTR=0x0000;
	
	RCC_AHBENR=0x0014;
	RCC_APB1ENR=0x0000;
	RCC_APB2ENR=0x0000;
	
	RCC_CR|=0x0001;
}


void VcterTable_Configuration()
{
	SCB_VTOR=0x08000000|((u32)0x0000&(u32)0x1FFFFF80);
}


void SystemClock_Configuration(u8 PLLMul)
{
	u32 temp;
	
	RCC_CR|=(1<<16);//外部高速时钟使能
	while(!(RCC_CR>>17));//等待外部高速时钟就绪
	
	RCC_CFGR=0x00000400;//APB1=DIV2;APB2=DIV1;AHB=DIV1; 
	
	PLLMul-=2;
	RCC_CFGR|=(PLLMul<<18);
	RCC_CFGR|=(1<<16);
	FLASH_ACR|=0x32;//设置FLASH的等待周期
	
	RCC_CR|=(1<<24);
	while(!(RCC_CR>>25));
	
	RCC_CFGR&=0xfffffffc;
	RCC_CFGR|=0x00000002;
	
	do
	{
		temp=RCC_CFGR >> 2;
		temp&=0x0003;
	}
	while(temp!=0x0002);
}


void System_Init()
{
	System_Reset();
	VcterTable_Configuration();
	SystemClock_Configuration(9);
}


/*
函数名称Interrupt_Group
函数功能：中断分组设置
参数：INT_Group中断组编号0~4
*/
void Interrupt_Group()
{
	u32 temp,temp1;
	temp1=(~INT_Group)&0x07;
	temp1<<=8;
	temp=SCB_AIRCR;
	temp&=0x0000f8ff;
	temp|=0x05fa0000;
	temp|=temp1;
	SCB_AIRCR=temp;
}

/*
函数名称Interrupt_Priority
函数功能：中断优先级设置
参数：u8 channel(中断编号),u8 grab(抢占优先级),u8 respon(响应优先级)
*/
void Interrupt_Priority(u8 channel,u8 grab,u8 respon)
{
	u32 temp;
	temp=grab<<(4-INT_Group);
	temp|=respon&(0x0f>>INT_Group);
	temp&=0x0f;
	             
	NVIC_ISER[channel/32]|=1<<(channel%32);
	NVIC_IP[channel]|=temp<<4;
}


/*
函数名称：Ex_Interrupt_Config
函数功能：外部中断配置
参数：GPIOx_Type GPIOx(外部中断线),u8 BITx(外部中断线编号0~16),TRIM_Type TRIM(触发模式：1下降沿触发；2上升沿触发；3双边沿触发(任意电平变化触发))
*/
void Ex_Interrupt_Config(GPIOx_Type GPIOx,u8 BITx,TRIM_Type TRIM)
{
	u8 EXT_addr;
	u8 EXT_offset;
	EXT_addr=BITx/4;//得到中断寄存器组的编号
	EXT_offset=(BITx%4)*4; 
	RCC_APB2ENR|=1<<0;//使能io复用时钟			 
	AFIO_EXTICR[EXT_addr]&=~(0x000F<<EXT_offset);//清除原来设置
	AFIO_EXTICR[EXT_addr]|=GPIOx<<EXT_offset;//EXTI.BITx映射到GPIOx.BITx 
	//自动设置
	EXTI_IMR|=1<<BITx;//  开启line BITx上的中断
	//EXTI->EMR|=1<<BITx;//不屏蔽line BITx上的事件 (如果不屏蔽这句,在硬件上是可以的,但是在软件仿真的时候无法进入中断!)
 	if(TRIM&0x01)EXTI_FTSR|=1<<BITx;//line BITx上事件下降沿触发
	if(TRIM&0x02)EXTI_RTSR|=1<<BITx;//line BITx上事件上升降沿触发	
}
