



#include "uart.h"
#include "uart_process.h"



void USART1_Init(void)
{
	RCC_APB2ENR|=1<<2;       //使能GPIOA(串口引脚端口)时钟	
	GPIOA_CRH&=0xFFFFF00F;   
	GPIOA_CRH|=0x000008B0;   //设置GPIOA.9为推挽输出模式   设置GPIOA.10为上下拉输入模式
	RCC_APB2ENR|=1<<14;      //使能串口1时钟
	RCC_APB2RSTR|=1<<14;     //复位串口1
	RCC_APB2RSTR&=~(1<<14);  //结束复位串口1


	
	USART1_BRR=APB2CLK/9600;//串口1波特率设置
	USART1_CR1=(1<<13)|(1<<12)|(1<<10)|(1<<5)|(1<<3)|(1<<2);
//	USART2_CR1|=0x240c;        //串口1  数据位0b 0010 0100 0000 1100
//	USART2_CR1|=1<<2;          //串口1	使能接收
//	USART2_CR1|=1<<3;          //串口1	使能发送
//	USART2_CR1|=1<<5;          //串口1  接收中断使能
//	USART2_CR1&=~(1<<9);       //串口1	偶校验
//	USART2_CR1|=1<<10;         //串口1  使能校验控制
//	USART2_CR1|=1<<12;         //串口1  9位数据，8数据位+检验位
//	USART2_CR1|=1<<13;         //串口1  USART模块使能
	Interrupt_Priority(37,2,0);  //使能串口1中断 抢占优先级3响应优先级3
	
	
	SendRemain=0;
	SendCount=0;	
	ReceiveCount=0;
	ReceiveCountLast=0;
	PlcCommStatus=0;
	CommFlag=0;

}


void  USART1_IRQHandler(void)
{
	if(USART1_SR&(1<<5))
	{
		ReceiveBuffer[ReceiveCount]=USART1_DR;
		ReceiveCount++;
	}
}


