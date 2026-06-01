



#include"port.h"

void PORT_Init(void)
{
#ifdef LVTest
	u16 i;
#endif
	
	RCC_APB2ENR|=(1<<5)|(1<<4)|(1<<3)|(1<<2)|(1<<0);//使能GPIOD和GPIOC、GPIOB、GPIOA、AFIO的时钟
	AFIO_MAPR=(AFIO_MAPR&0xF8FFFFFF)|0x04000000;//SWJ_CFG=0b100//关闭JTAG_DP关闭SW_DP，PA13、PA14、PA15、PB3、PB4可作为通用IO
		
	GPIOA_CRL=0x11118B00;//设置PA0(AIN0)、PA1(AIN1)为模拟输入模式//设置PA4(AOUT0)、PA5(AOUT1)为模拟输出//设置PA6~PA7(Y12~Y13)为通用推挽输出模式//
	GPIOA_CRH=0x888888B8;//设置PA8(X15)PA11~PA15(X16~X17 X20~X22)为上下拉输入模式  
	GPIOA_ODR=0xFF30;//PA0~PA15初始化为高电平
	
	GPIOB_CRL=0x11118811;//设置PB0(RUN指示)、PB1(ERROR指示)为通用推挽输出模式、PB2(RUN/STOP切换)、PB3(HLVD低压检测)为上下拉输入模式//设置PB4~PB7(Y0、Y1、Y2、Y3)为通用推挽输出模式
	GPIOB_CRH=0x88888811;//设置PB8~PB9(Y4、Y5)为通用推挽输出模式//设置PB10~PB15(X3~X7、X10)为上下拉输入模式
	GPIOB_ODR=0xFC0C;//PB0~PB15初始化为高电平
	
	GPIOC_CRL=0x88111111;//设置PC0~PC5(Y6、Y7、Y10、Y11、Y14、Y15)为通用推挽输出模式 //设置PC6~PC7(X6~X7)为上下拉输入模式
	GPIOC_CRH=(GPIOC_CRH&0xFFF00000)|0x00088888;//设置PC8~PC12(X10~X11 X20~X22)为上下拉输入模式
	GPIOC_ODR=0xFFC0;//PC0~PC3(Y6、Y7、Y10、Y11)、PC4~PC5(Y14、Y15)初始化为低电平//PC6~PC12(X6、X7、X10、X11、X20、X21、X22)初始化为低电平
#ifdef LVTest
	i=0;
	while(i<500)
	{
		MyDelay(10,us);
		if(GPIOB_IDR&(1<<3))
			i=0;
		else//PB3==0;
			i++;
	}
#endif	
}
/*
PB4~PB9--Y0~Y5
PC0~PC3--Y6~Y7 Y10~Y11
PA6~PA7--Y12~Y13
PC4~PC5--Y14~Y15

PB10~PB15  X0~X5
PC6~PC9    X6~X11
PA8        X12
PA11~PA15  X13~X17	
PC10~PC12  X20~X22	
*/		

vu16 FLT_FROM(vu16 temp)
{ 
	switch(temp)
	{
		case 0:temp=2;break;//0.2ms
		case 1:temp=4;break;//0.4ms
		case 2:temp=8;break;//0.8ms
		case 3:temp=0x10;break;//1.6ms
		case 5:temp=0x20;break;//3.2ms
		case 6:temp==0x40;break;//6.4ms
	//case 7:
		default:temp=0x80;break;//12.8ms
	}
	return temp;
}

void PLC_Input(void)
{
	vu32 temp_DWX=PLCData.DWORD[0];
	vu16 temp1=0x97;
	vu16 temp;
	temp1=PLC_SYS2[temp1];
	temp=FLT_FROM(temp1&0x0F);
	if(FT_OFF[0]>temp)
		temp_DWX&=~(1<<0);
	else if(FT_ON[0]>temp)
		temp_DWX|=1<<0;
	if(FT_OFF[1]>temp)
		temp_DWX&=~(1<<1);
	else if(FT_ON[1]>temp)
		temp_DWX|=1<<1;
	if(FT_OFF[2]>temp)
		temp_DWX&=~(1<<2);
	else if(FT_ON[2]>temp)
		temp_DWX|=1<<2;
	if(FT_OFF[3]>temp)
		temp_DWX&=~(1<<3);
	else if(FT_ON[3]>temp)
		temp_DWX|=1<<3;
	
	temp=FLT_FROM(temp1>>4);
	if(FT_OFF[4]>temp)
		temp_DWX&=~(1<<4);
	else if(FT_ON[4]>temp)
		temp_DWX|=1<<4;
	if(FT_OFF[5]>temp)
		temp_DWX&=~(1<<5);
	else if(FT_ON[5]>temp)
		temp_DWX|=1<<5;
	if(FT_OFF[6]>temp)
		temp_DWX&=~(1<<6);
	else if(FT_ON[6]>temp)
		temp_DWX|=1<<6;
	if(FT_OFF[7]>temp)
		temp_DWX&=~(1<<7);
	else if(FT_ON[7]>temp)
		temp_DWX|=1<<7;
	
	temp1=0x96;
	temp1=PLC_SYS2[temp1];
	temp=FLT_FROM(temp1&0x0F);
	if(FT_OFF[8]>temp)
		temp_DWX&=~(1<<8);
	else if(FT_ON[8]>temp)
		temp_DWX|=1<<8;
	if(FT_OFF[9]>temp)
		temp_DWX&=~(1<<9);
	else if(FT_ON[9]>temp)
		temp_DWX|=1<<9;
	if(FT_OFF[10]>temp)
		temp_DWX&=~(1<<10);
	else if(FT_ON[10]>temp)
		temp_DWX|=1<<10;
	if(FT_OFF[11]>temp)
		temp_DWX&=~(1<<11);
	else if(FT_ON[11]>temp)
		temp_DWX|=1<<11;
	
	temp=FLT_FROM(temp1>>4);
	if(FT_OFF[12]>temp)
		temp_DWX&=~(1<<12);
	else if(FT_ON[12]>temp)
		temp_DWX|=1<<12;
	if(FT_OFF[13]>temp)
		temp_DWX&=~(1<<13);
	else if(FT_ON[13]>temp)
		temp_DWX|=1<<13;
	if(FT_OFF[14]>temp)
		temp_DWX&=~(1<<14);
	else if(FT_ON[14]>temp)
		temp_DWX|=1<<14;
	if(FT_OFF[15]>temp)
		temp_DWX&=~(1<<15);
	else if(FT_ON[15]>temp)
		temp_DWX|=1<<15;
	
	if(FT_OFF[0x10]>temp)
		temp_DWX&=~(1<<16);
	else if(FT_ON[0x10]>temp)
		temp_DWX|=1<<16;
	if(FT_OFF[0x11]>temp)
		temp_DWX&=~(1<<17);
	else if(FT_ON[0x11]>temp)
		temp_DWX|=1<<17;
	if(FT_OFF[0x12]>temp)
		temp_DWX&=~(1<<18);
	else if(FT_ON[0x12]>temp)
		temp_DWX|=1<<18;

	PLCData.DWORD[0]=temp_DWX;
}
void PLC_Output(void)
{
	u16 temp;
	if(PlcStatus==1)
	{
		temp=PLCData.W.BIT.WORD[0x10];
		GPIOB_ODR=(GPIOB_ODR&0xFC0F)|((temp<<4)&0x03F0);//PB4~PB9(Y0~Y5)
		GPIOC_ODR=(GPIOC_ODR&0xFFC0)|((temp>>6)&0x000F)|((temp>>8)&0x0030);//PC0~PC3(Y6~Y11)、PC4~PC5(Y14~Y15)
		GPIOA_ODR=(GPIOA_ODR&0xFF3F)|((temp>>4)&0x00C0);//PA6~PA7(Y12~Y13)
	}
	else//PLC停止运行或出错禁止输出
	{
		GPIOB_BRR=0x03F0;//PB4~PB9(Y0~Y5)设为低电平
		GPIOC_BRR=0x003F;//PC0~PC3(Y6~Y11)、PC4~PC5(Y16~Y17)设为低电平
		GPIOA_BRR=0x00C0;//PA6~PA7(Y12~Y13)设为低电平
	}
	
	if(PlcStatus==1)//运行状态
	{
		GPIOB_BSRR=1<<0;//PB0为高电平，RUN灯亮
		GPIOB_BRR=1<<1;//PB1为低电平，ERROR灯灭
	}
	else//停止状态
	{
		GPIOB_BRR=1<<0;//PB0为低电平，RUN灯灭
		if(PlcStatus==5)//错误状态
			GPIOB_BSRR=1<<1;//PB1为高电平，ERROR灯亮
		else//if(PlcStatus!=5)
			GPIOB_BRR=1<<1;//PB1为低电平，ERROR灯灭
	}
}

