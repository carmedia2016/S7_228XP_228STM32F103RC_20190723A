



#include "uart_process.h"
#include "about_plc_run.h"


const u8 HEX_ASCII[]={
0x30,0x31,0x32,0x33,0x34,0x35,0x36,0x37,0x38,0x39,0x41,0x42,0x43,0x44,0x45,0x46};
const u8 ASCII_HEX[0x47]={
0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
0x00,0x01,0x02,0x03,0x04,0x05,0x06,0x07,0x08,0x09,0x00,0x00,0x00,0x00,0x00,0x00,
0x00,0x0A,0x0B,0x0C,0x0D,0x0E,0x0F};
const u8 CCC1_68H17H[]={
0x68,0x17,0x17,0x68,0x00,0x02,0x08,0x32,0x03,0x00,0x00,0xCC,0xC1,0x00,0x08,0x00,
0x00,0x00,0x00,0xF0,0x01,0x00,0x01,0x00,0x01,0x00,0xF0,0xB7,0x16};


const u8 R0C_00_06_00_01_12_08_12_48_0C_1DH[]={
0x68,0x1D,0x1D,0x68,0x00,0x02,0x08,0x32,0x07,0x00,0x00,0x00,0x00,0x00,0x0C,0x00,
0x04,0x00,0x01,0x12,0x08,0x12,0x88,0x0C,0x01,0x00,0x00,0x00,0x00,0xFF,0x09,0x00,
0x00,0x1D,0x16};

const u8 R0C_00_08_00_01_12_08_12_48_10_1DH[]={
0x68,0x1D,0x1D,0x68,0x00,0x02,0x08,0x32,0x07,0x00,0x00,0x00,0x00,0x00,0x0C,0x00,
0x04,0x00,0x01,0x12,0x08,0x12,0x88,0x10,0x01,0x00,0x00,0x00,0x00,0x0A,0x00,0x00,
0x00,0x23,0x16};

const u8 R0C_00_20_00_01_12_08_12_48_0C_1EH[]={
0x68,0x1E,0x1E,0x68,0x00,0x02,0x08,0x32,0x07,0x00,0x00,0x00,0x00,0x00,0x0C,0x00,
0x05,0x00,0x01,0x12,0x08,0x12,0x88,0x0C,0x01,0x00,0x00,0x00,0x00,0xFF,0x09,0x00,
0x01,0xFF,0x1E,0x16};

const u8 R08_00_04_00_01_12_04_11_43_01_39H[]={
0x68,0x39,0x39,0x68,0x00,0x02,0x08,0x32,0x07,0x00,0x00,0x00,0x00,0x00,0x0C,0x00,
0x20,0x00,0x01,0x12,0x08,0x12,0x83,0x01,0x01,0x00,0x00,0x00,0x00,0xFF,0x09,0x00,
0x1C,0x30,0x38,0x00,0x01,0x30,0x45,0x00,0x00,0x30,0x43,0x00,0x00,0x30,0x41,0x00,
0x01,0x30,0x42,0x00,0x02,0x30,0x44,0x00,0x00,0x30,0x46,0x00,0x00,0x66,0x16};

const u8 R08_00_04_00_01_12_04_11_45_02_1DH[]={
0x68,0x1D,0x1D,0x68,0x00,0x02,0x08,0x32,0x07,0x00,0x00,0x00,0x00,0x00,0x0C,0x00,
0x04,0x00,0x01,0x12,0x08,0x12,0x85,0x02,0x00,0x00,0x00,0xD6,0x03,0x0A,0x00,0x00,
0x00,0xEA,0x16};

const u8 R08_00_06_00_01_12_04_11_43_02_21H[]={
0x68,0x21,0x21,0x68,0x00,0x02,0x08,0x32,0x07,0x00,0x00,0x00,0x00,0x00,0x0C,0x00,
0x08,0x00,0x01,0x12,0x08,0x12,0x83,0x02,0x01,0x00,0x00,0x00,0x00,0xFF,0x09,0x00,
0x04,0x00,0x01,0x22,0x13,0x4C,0x16};




const u8 FF880D_1DH1FH[]={
0x68,0x1F,0x1F,0x68,0x00,0x02,0x08,0x32,0x07,0x00,0x00,0x00,0x00,0x00,0x0C,0x00,
0x06,0x00,0x01,0x12,0x08,0x12,0x88,0x0D,0x01,0x00,0x00,0x00,0x00,0xFF,0x09,0x00,
0x02,0x00,0x02,0x24,0x16};

const u8 FF8817_1DH41H[]={
0x68,0x41,0x41,0x68,0x00,0x02,0x08,0x32,0x07,0x00,0x00,0x00,0x00,0x00,0x0C,0x00,
0x28,0x00,0x01,0x12,0x08,0x12,0x88,0x17,0x01,0x00,0x00,0x00,0x00,0xFF,0x09,0x00,
0x24,0x00,0x10,0x20,0x20,0x20,0x20,0x20,0x20,0x20,0x20,0x20,0x20,0x20,0x20,0x20,
0x20,0x20,0x20,0x00,0x04,0x20,0x20,0x20,0x20,0x00,0xC1,0x00,0x02,0x00,0x00,0x00,
0x00,0x00,0x00,0x00,0x00,0xC7,0x16};

const u8 FF1308_21H47H[]={
0x68,0x47,0x47,0x68,0x00,0x02,0x08,0x32,0x07,0x00,0x00,0x00,0x00,0x00,0x0C,0x00,
0x2E,0x00,0x01,0x12,0x08,0x12,0x83,0x03,0x01,0x00,0x00,0x00,0x00,0xFF,0x09,0x00,
0x2A,0x01,0x00,0x00,0x26,0x22,0x00};

const u8 Reply1AHFor13H_10H[]={
0x68,0x10,0x10,0x68,0x00,0x02,0x08,0x32,0x03,0x00,0x00,0x00,0x00,0x00,0x01,0x00,
0x00,0x00,0x00,0x1A,0x5A,0x16};
const u8 ReplyD241HFor11H_0FH[]={
0x68,0x0F,0x0F,0x68,0x00,0x02,0x08,0x32,0x03,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
0x00,0xD2,0x41,0x52,0x16};
const u8 Reply8404HFor11H_0FH[]={
0x68,0x0F,0x0F,0x68,0x00,0x02,0x08,0x32,0x03,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
0x00,0x84,0x04,0xC7,0x16};

const u8 R1BH1CH38H42H_1FH[]={
0x68,0x1F,0x1F,0x68,0x00,0x02,0x08,0x32,0x01,0x00,0x00,0x00,0x00,0x00,0x12,0x00,
0x00,0x1B,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x09,0x5F,0x30,0x38,0x30,0x30,0x30,
0x30,0x31,0x50,0x7B,0x16}; 


const u8 Reply1FHFor13H_10H[]={
0x68,0x10,0x10,0x68,0x00,0x02,0x08,0x32,0x03,0x00,0x00,0x00,0x00,0x00,0x01,0x00,
0x00,0x00,0x00,0x1F,0x5F,0x16};

const u8 Reply28HFor13H_10H[]={
0x68,0x10,0x10,0x68,0x00,0x02,0x08,0x32,0x03,0x00,0x00,0x00,0x00,0x00,0x01,0x00,
0x00,0x00,0x00,0x28,0x68,0x16 };
const u8 Reply29HFor13H_10H[]={
0x68,0x10,0x10,0x68,0x00,0x02,0x08,0x32,0x03,0x00,0x00,0x00,0x00,0x00,0x01,0x00,
0x00,0x00,0x00,0x29,0x69,0x16 };

const u8 ReplyAfterWrite[]={
0x68,0x12,0x12,0x68,0x00,0x02,0x08,0x32,0x03,0x00,0x00,0x00,0x00,0x00,0x02,0x00,
0x01,0x00,0x00,0x05,0x01,0xFF,0x47,0x16};


vu16 AddressBaseFrom(u8 input)
{
	u32 output;
	switch(input)
	{
		case 0x04:output=0x0060;break;//S状态继电器
		case 0x05:output=0x00C0;break;//SM特殊存储器
		case 0x06:output=0x3300;break;//AI输入模拟量
		case 0x07:output=0x3380;break;//AQ输出模拟量
		case 0x1E:output=0x0000;break;//C计数器
		case 0x1F:output=0x0000;break;//T定时器
		case 0x20:output=0x0000;break;//高速计数器
		case 0x81:output=0x0000;break;//I输入继电器
		case 0x82:output=0x0020;break;//Q输出继电器
		case 0x83:output=0x0040;break;//M中间继电器
		case 0x84:output=0x0300;break;//V变量								
	}
	return output;
}

void Reply_1Bor1C_38or41or42(vu8 temp1,vu8 temp2,vu8 mod)
{
	vu16 k;
	for(k=0;k<0x23;k++)
		SendBuffer[k]=R1BH1CH38H42H_1FH[k+1];
	if(mod==0)
	{
		SendBuffer[0x0A]=ReceiveBufferLast[0x0B];
		SendBuffer[0x0B]=ReceiveBufferLast[0x0C];
		SendBuffer[0x22]+=SendBuffer[0x0A]+SendBuffer[0x0B];
	}
	else//if(mod!=0)
	{
		SendBuffer[0x0B]++;
		SendBuffer[0x22]++;
	}
	if(temp1==0x1C)
	{
		SendBuffer[0x10]=0x1C;//SendBuffer[0x10]=0x1B+0x01=0x1C;
		SendBuffer[0x22]++;
	}
	if(temp2==0x41)
	{
		SendBuffer[0x1B]=0x41;//SendBuffer[0x1B]=0x38+0x09=0x41;
		SendBuffer[0x20]=0x30;//SendBuffer[0x20]=0x31-0x01=0x30;
		SendBuffer[0x22]+=0x08;
	}
	else if(temp2==0x42)
	{
		SendBuffer[0x1B]=0x42;//SendBuffer[0x1B]=0x38+0x0A=0x42;
		SendBuffer[0x20]=0x30;//SendBuffer[0x20]=0x31-0x01=0x30;
		SendBuffer[0x22]+=0x09;
	}
	SendBuffer[0x23]=0x16;
	USART1_DR=0x68;
	SendRemain=0x24;
}

void SendFill(const u8*Q,vu16 length)
{
	vu16 k;
	for(k=0;k<length;k++)
		SendBuffer[k]=Q[k+1];
	SendBuffer[length-1]+=ReceiveBufferLast[0x0B]+ReceiveBufferLast[0x0C];
	SendBuffer[0x0A]=ReceiveBufferLast[0x0B];
	SendBuffer[0x0B]=ReceiveBufferLast[0x0C];
	SendBuffer[length]=0x16;
	USART1_DR=0x68;
	SendRemain=length+1;
}



void Monitor(void)
{
	vu8  step;
	vu8  enable;
	vu8  CheckSum;
	vu16 m;
	vu16 shu;
	vu16 addr;
	vu32 MC_BIT;
	vu32 ACC_BIT;
	vu32 STACK;
	vu32 STEP0;
	vu32 STEP1;
	vu32 STEP2;
	vu32 STEP3;
	vu32 STEP4;
	vu16 temp;
//	enable=0;
	CheckSum=0;
	ACC_BIT=0;
	STACK=0;
	MC_BIT=1;
	m=0x24;
	addr=PLC_PROG_TABLE[MonitorStart-1];
	if(PLCData.W.ENABLE.BYTE[(addr>>3)]&(1<<(addr&0x7)))
		enable=1;
	else//if((PLCData.W.ENABLE.BYTE[(addr>>3)]&(1<<(addr&0x7)))==0)
		enable=0;
	for(shu=0;shu<MonitorLength;shu++)
	{
		STEP0=PLC_PROG_NEW[addr];
		switch(STEP0>>24)
		{
			case 0x00://LD BITnn
			case 0x07://LDI Im.n
			{
				SendBuffer[m]=0x02;
				m++;
				if(enable)//指令有执行
				{
					STEP2=PLCData.BYTE[((STEP0&0xFFFFFF)>>3)];//STEP2=PLCData.WORD[((u16)STEP0)>>4];
					STEP2>>=STEP0&0x07;//STEP2>>=STEP0&0x0F;
					ACC_BIT<<=1;
					ACC_BIT|=(STEP2&0x01);
					if((STEP2&0x01)==0)
					{
						SendBuffer[m]=0x80;
						CheckSum=CheckSum+0x82;
					}
					else//if((STEP2&0x01)==1)
					{
						if(ACC_BIT&MC_BIT&0x01)
						{
							SendBuffer[m]=0xC1;
							CheckSum=CheckSum+0xC3;
						}	
						else//if((ACC_BIT&MC_BIT&0x01)==0)
						{
							SendBuffer[m]=0xC0;
							CheckSum=CheckSum+0xC0;
						}
					}
				}
				else//if(enable==0)//指令被跳过
				{
					SendBuffer[m]=0x00;
					CheckSum=CheckSum+0x02;
				}
				m++;
				SendBuffer[m]=0x00;
				m++;
				addr++;
				break;
			}
			case 0x01://LDN BITnn
			case 0x08://LDNI Im.n
			{
				SendBuffer[m]=0x02;
				m++;
				if(enable)//指令有执行
				{
					STEP2=PLCData.BYTE[((STEP0&0xFFFFFF)>>3)];//STEP2=PLCData.WORD[((u16)STEP0)>>4];
					STEP2>>=STEP0&0x07;//STEP2>>=STEP0&0x0F;
					ACC_BIT<<=1;
					ACC_BIT|=(~STEP2)&0x01;
					if((~STEP2&0x01)==0)
					{
						SendBuffer[m]=0x80;
						CheckSum=CheckSum+0x82;
					}
					else//if((STEP2&0x01)==1)
					{
						if(ACC_BIT&MC_BIT&0x01)
						{
							SendBuffer[m]=0xC1;
							CheckSum=CheckSum+0xC3;
						}	
						else//if((ACC_BIT&MC_BIT&0x01)==0)
						{
							SendBuffer[m]=0xC0;
							CheckSum=CheckSum+0xC2;
						}
					}
				}
				else//if(enable==0)//指令被跳过
				{
					SendBuffer[m]=0x00;
					CheckSum=CheckSum+0x02;
				}
				m++;
				SendBuffer[m]=0x00;
				m++;
				addr++;
				break;
			}
			case 0x02://AND BITnn//A bit
			case 0x09://ANDI Im.n
			{
				SendBuffer[m]=0x02;
				m++;
				if(enable)//指令有执行
				{
					STEP2=PLCData.BYTE[((STEP0&0xFFFFFF)>>3)];//STEP2=PLCData.WORD[((u16)STEP0)>>4];
					STEP2>>=STEP0&0x07;//STEP2>>=STEP0&0x0F;
					ACC_BIT&=(STEP2|0xFFFFFFFE);
					if((STEP2&0x01)==0)
					{
						SendBuffer[m]=0x80;
						CheckSum=CheckSum+0x82;
					}
					else//if((STEP2&0x01)==1)
					{
						if(ACC_BIT&MC_BIT&0x01)
						{
							SendBuffer[m]=0xC1;
							CheckSum=CheckSum+0xC3;
						}	
						else//if((ACC_BIT&MC_BIT&0x01)==0)
						{
							SendBuffer[m]=0xC0;
							CheckSum=CheckSum+0xC2;
						}
					}
				}
				else//if(enable==0)//指令被跳过
				{
					SendBuffer[m]=0x00;
					CheckSum=CheckSum+0x02;
				}
				m++;
				SendBuffer[m]=0x00;
				m++;					
				addr++;
				break;
			}
			case 0x03://ANDN BITnn//AN bit
			case 0x0A://ANDI Im.n
			{
				SendBuffer[m]=0x02;
				m++;
				if(enable)//指令有执行
				{
					STEP2=PLCData.BYTE[((STEP0&0xFFFFFF)>>3)];//STEP2=PLCData.WORD[((u16)STEP0)>>4];
					STEP2>>=STEP0&0x07;//STEP2>>=STEP0&0x0F;
					ACC_BIT&=(~STEP2)|0xFFFFFFFE;
					if((~STEP2&0x01)==0)
					{
						SendBuffer[m]=0x80;
						CheckSum=CheckSum+0x82;
					}
					else//if((STEP2&0x01)==1)
					{
						if(ACC_BIT&MC_BIT&0x01)
						{
							SendBuffer[m]=0xC1;
							CheckSum=CheckSum+0xC3;
						}	
						else//if((ACC_BIT&MC_BIT&0x01)==0)
						{
							SendBuffer[m]=0xC0;
							CheckSum=CheckSum+0xC2;
						}
					}
				}
				else//if(enable==0)//指令被跳过
				{
					SendBuffer[m]=0x00;
					CheckSum=CheckSum+0x02;
				}
				m++;
				SendBuffer[m]=0x00;
				m++;					
				addr++;
				break;
			}
			case 0x04://OR BITnn//O bit
			case 0x0B://ORI Im.n
			{
				SendBuffer[m]=0x02;
				m++;
				if(enable)//指令有执行
				{
					STEP2=PLCData.BYTE[((STEP0&0xFFFFFF)>>3)];//STEP2=PLCData.WORD[((u16)STEP0)>>4];
					STEP2>>=STEP0&0x07;//STEP2>>=STEP0&0x0F;
					ACC_BIT|=(STEP2&0x01);
					if((STEP2&0x01)==0)
					{
						SendBuffer[m]=0x80;
						CheckSum=CheckSum+0x82;
					}
					else//if((STEP2&0x01)==1)
					{
						if(ACC_BIT&MC_BIT&0x01)
						{
							SendBuffer[m]=0xC1;
							CheckSum=CheckSum+0xC3;
						}	
						else//if((ACC_BIT&MC_BIT&0x01)==0)
						{
							SendBuffer[m]=0xC0;
							CheckSum=CheckSum+0xC2;
						}
					}
				}
				else//if(enable==0)//指令被跳过
				{
					SendBuffer[m]=0x00;
					CheckSum=CheckSum+0x02;
				}
				m++;
				SendBuffer[m]=0x00;
				m++;
				addr++;
				break;
			}
			case 0x05://ORN BITnn//ON  bit
			case 0x0C://ORNI Im.n
			{
				SendBuffer[m]=0x02;
				m++;
				if(enable)//指令有执行
				{
					STEP2=PLCData.BYTE[((STEP0&0xFFFFFF)>>3)];//STEP2=PLCData.WORD[((u16)STEP0)>>4];
					STEP2>>=STEP0&0x07;//STEP2>>=STEP0&0x0F;
					ACC_BIT|=(~STEP2)&0x01;
					if((~STEP2&0x01)==0)
					{
						SendBuffer[m]=0x80;
						CheckSum=CheckSum+0x82;
					}
					else//if((STEP2&0x01)==1)
					{
						if(ACC_BIT&MC_BIT&0x01)
						{
							SendBuffer[m]=0xC1;
							CheckSum=CheckSum+0xC3;
						}	
						else//if((ACC_BIT&MC_BIT&0x01)==0)
						{
							SendBuffer[m]=0xC0;
							CheckSum=CheckSum+0xC2;
						}
					}
				}
				else//if(enable==0)//指令被跳过
				{
					SendBuffer[m]=0x00;
					CheckSum=CheckSum+0x02;
				}
				m++;
				SendBuffer[m]=0x00;
				m++;
				addr++;
				break;
			}
			case 0x06://OUT BITnn//= bit
			case 0x0D://OUTI Qm.n
			{
				SendBuffer[m]=0x02;
				m++;
				if(enable)//指令有执行
				{
					STEP2=PLCData.BYTE[((STEP0&0xFFFFFF)>>3)];//STEP2=PLCData.WORD[((u16)STEP0)>>4];
					STEP2>>=STEP0&0x07;//STEP2>>=STEP0&0x0F;
					if((STEP2&0x01)==0)
					{
						SendBuffer[m]=0x80;
						CheckSum=CheckSum+0x82;
					}
					else//if((STEP2&0x01)==1)
					{
						if(ACC_BIT&MC_BIT&0x01)
						{
							SendBuffer[m]=0xC1;
							CheckSum=CheckSum+0xC3;
						}	
						else//if((ACC_BIT&MC_BIT&0x01)==0)
						{
							SendBuffer[m]=0xC0;
							CheckSum=CheckSum+0xC2;
						}
					}
				}
				else//if(enable==0)//指令被跳过
				{
					SendBuffer[m]=0x00;
					CheckSum=CheckSum+0x02;
				}
				m++;
				SendBuffer[m]=0x00;
				m++;
				addr++;
				break;
			}
				
			case 0x90://LDW=
			case 0x92://ANDW=
			case 0x94://ORW=
			case 0x96://LDW<=
			case 0x98://LDW>=
			case 0x9A://ANDW<=
			case 0x9C://ANDW>=
			case 0x9E://ORW<=
			case 0xA0://ORW>=
			{
				SendBuffer[m]=0x06;
				m++;
				if(enable)//指令有执行
				{
					STEP1=PLC_PROG_NEW[(addr+1)];
					temp=(STEP0>>4)&0x0F;
					if(temp==0x04)
						STEP3=STEP1>>16;
					else if(temp==0x00)
						STEP3=GET_U16_FROM(STEP1>>16);
					temp=STEP0&0x0F;
					if(temp==0x04)
						STEP4=STEP1&0xFFFF;
					else if(temp==0x00)
						STEP4=GET_U16_FROM(STEP1&0xFFFF);	
					switch(STEP0>>24)
					{
						case 0x90://LDW=
						{
							ACC_BIT<<=1;
							if(STEP3==STEP4)
							{
								ACC_BIT |= 1;
								SendBuffer[m]=0xC1;
								CheckSum=CheckSum+0xC7;
							}
							else//if(STEP3!=STEP4)
							{
								SendBuffer[m]=0x80;
								CheckSum=CheckSum+0x86;
							}
							break;
						}
						case 0x92://ANDW=
						{
							if(STEP3!=STEP4)
							{
								ACC_BIT &= 0xFFFFFFFE; 
								SendBuffer[m]=0x80;
								CheckSum=CheckSum+0x86;
							}
							else//if(STEP3==STEP4)
							{
								if(ACC_BIT&MC_BIT&0x01)
								{
									SendBuffer[m]=0xC1;
									CheckSum=CheckSum+0xC7;
								}
								else//if((ACC_BIT&MC_BIT&0x01)==0)
								{
									SendBuffer[m]=0xC0;
									CheckSum=CheckSum+0xC6;
								}
							}
							break;
						}
						case 0x94://ORW=
						{
							if(STEP3==STEP4)
							{
								ACC_BIT |= 1;
								SendBuffer[m]=0xC1;
								CheckSum=CheckSum+0xC7;
							}
							else//if(STEP3!=STEP4)
							{
								SendBuffer[m]=0x80;
								CheckSum=CheckSum+0x86;
							}
							break;
						}
						case 0x96://LDW<=
						{
							ACC_BIT<<=1;
							if(STEP3<=STEP4)
							{
								ACC_BIT |= 1;	
								SendBuffer[m]=0xC1;
								CheckSum=CheckSum+0xC7;
							}
							else//if(STEP3>STEP4)
							{
								SendBuffer[m]=0x80;
								CheckSum=CheckSum+0x86;
							}
							break;
						}
						case 0x98://LDW>=
						{
							ACC_BIT<<=1;
							if(STEP3>=STEP4)
							{
								ACC_BIT |= 1;
								SendBuffer[m]=0xC1;
								CheckSum=CheckSum+0xC7;
							}
							else//if(STEP3<STEP4)
							{
								SendBuffer[m]=0x80;
								CheckSum=CheckSum+0x86;
							}
							break;
						}
						case 0x9A://ANDW<=
						{
							if(STEP3>STEP4)
							{
								ACC_BIT &= 0xFFFFFFFE;
								SendBuffer[m]=0x80;
								CheckSum=CheckSum+0x86;
							}
							else//if(STEP3<=STEP4)
							{
								if(ACC_BIT&MC_BIT&0x01)
								{
									SendBuffer[m]=0xC1;
									CheckSum=CheckSum+0xC7;
								}
								else//if((ACC_BIT&MC_BIT&0x01)==0)
								{
									SendBuffer[m]=0xC0;
									CheckSum=CheckSum+0xC6;
								}
							}
							break;
						}
						case 0x9C://ANDW>=
						{
							if(STEP3<STEP4)
							{
								ACC_BIT &= 0xFFFFFFFE;
								SendBuffer[m]=0x80;
								CheckSum=CheckSum+0x86;
							}
							else//if(STEP3>=STEP4)
							{
								if(ACC_BIT&MC_BIT&0x01)
								{
									SendBuffer[m]=0xC1;
									CheckSum=CheckSum+0xC7;
								}
								else//if((ACC_BIT&MC_BIT&0x01)==0)
								{
									SendBuffer[m]=0xC0;
									CheckSum=CheckSum+0xC6;
								}
							}
							break;
						}
						case 0x9E://ORW<=
						{
							if(STEP3<=STEP4)
							{
								ACC_BIT |= 1;	
								SendBuffer[m]=0xC1;
								CheckSum=CheckSum+0xC7;
							}
							else//if(STEP3>STEP4)
							{
								SendBuffer[m]=0x80;
								CheckSum=CheckSum+0x86;
							}
							break;
						}
						case 0xA0://ORW>=
						{
							if(STEP3>=STEP4)
							{
								ACC_BIT |= 1;
								SendBuffer[m]=0xC1;
								CheckSum=CheckSum+0xC7;
							}
							else//if(STEP3<STEP4)
							{
								SendBuffer[m]=0x80;
								CheckSum=CheckSum+0x86;
							}
							break;
						}
					}
					m++;
					SendBuffer[m]=0x00;
					m++;
					SendBuffer[m]=STEP3>>8;
					CheckSum=CheckSum+SendBuffer[m];
					m++;
					SendBuffer[m]=STEP3&0xFF;
					CheckSum=CheckSum+SendBuffer[m];
					m++;
					
					SendBuffer[m]=STEP4>>8;;
					CheckSum=CheckSum+SendBuffer[m];
					m++;
					SendBuffer[m]=STEP4&0xFF;
					CheckSum=CheckSum+SendBuffer[m];
					m++;
				}
				else//if(enable==0)//指令被跳过
				{
					CheckSum=CheckSum+0x06;
					for(temp=m+0x06;m<temp;m++)
						SendBuffer[m]=0x00;
				}
				addr+=2;
				break;
			}
			case 0x91://LDB=
			case 0x93://ANDB=
			case 0x95://ORB=
			case 0x97://LDB<=
			case 0x99://LDB>=
			case 0x9B://ANDB<=
			case 0x9D://ANDB>=
			case 0x9F://ORB<=
			case 0xA1://ORB>=
			{
				SendBuffer[m]=0x04;
				m++;
				if(enable)//指令有执行
				{
					STEP1=PLC_PROG_NEW[(addr+1)];
					temp=(STEP0>>4)&0x0F;
					if(temp==0x04)
						STEP3=STEP1>>16;
					else if(temp==0x00)
						STEP3=PLCData.BYTE[(STEP1>>16)];
					temp=STEP0&0x0F;
					if(temp==0x04)
						STEP4=STEP1&0xFFFF;
					else if(temp==0x00)
						STEP4=PLCData.BYTE[(STEP1&0xFFFF)];
					switch(STEP0>>24)
					{
						case 0x91://LDB=
						{
							ACC_BIT<<=1;
							if(STEP3==STEP4)
							{
								ACC_BIT |= 1;
								SendBuffer[m]=0xC1;
								CheckSum=CheckSum+0xC5;
							}
							else//if(STEP3!=STEP4)
							{
								SendBuffer[m]=0x80;
								CheckSum=CheckSum+0x84;
							}
							break;
						}
						case 0x93://ANDB=
						{
							if(STEP3!=STEP4)
							{
								ACC_BIT &= 0xFFFFFFFE;	
								SendBuffer[m]=0x80;
								CheckSum=CheckSum+0x84;
							}
							else//if(STEP3==STEP4)
							{
								if(ACC_BIT&MC_BIT&0x01)
								{
									SendBuffer[m]=0xC1;
									CheckSum=CheckSum+0xC5;
								}
								else//if((ACC_BIT&MC_BIT&0x01)==0)
								{
									SendBuffer[m]=0xC0;
									CheckSum=CheckSum+0xC4;
								}
							}
							break;
						}
						case 0x95://ORB=
						{
							if(STEP3==STEP4)
							{
								ACC_BIT |= 1;
								SendBuffer[m]=0xC1;
								CheckSum=CheckSum+0xC5;
							}
							else//if(STEP3!=STEP4)
							{
								SendBuffer[m]=0x80;
								CheckSum=CheckSum+0x84;
							}
							break;
						}
						case 0x97://LDB<=
						{
							ACC_BIT<<=1;
							if(STEP3<=STEP4)
							{
								ACC_BIT |= 1;
								SendBuffer[m]=0xC1;
								CheckSum=CheckSum+0xC5;
							}
							else//if(STEP3>STEP4)
							{
								SendBuffer[m]=0x80;
								CheckSum=CheckSum+0x84;
							}
							break;
						}
						case 0x99://LDB>=
						{
							ACC_BIT<<=1;
							if(STEP3>=STEP4)
							{
								ACC_BIT |= 1;
								SendBuffer[m]=0xC1;
								CheckSum=CheckSum+0xC5;
							}
							else//if(STEP3<STEP4)
							{
								SendBuffer[m]=0x80;
								CheckSum=CheckSum+0x84;
							}
							break;
						}
						case 0x9B://ANDB<=
						{
							if(STEP3>STEP4)
							{
								ACC_BIT &= 0xFFFFFFFE;
								SendBuffer[m]=0x80;
								CheckSum=CheckSum+0x84;
							}
							else//if(STEP3<=STEP4)
							{
								if(ACC_BIT&MC_BIT&0x01)
								{
									SendBuffer[m]=0xC1;
									CheckSum=CheckSum+0xC5;
								}
								else//if((ACC_BIT&MC_BIT&0x01)==0)
								{
									SendBuffer[m]=0xC0;
									CheckSum=CheckSum+0xC4;
								}
							}
							break;
						}
						case 0x9D://ANDB>=
						{
							if(STEP3<STEP4)
							{
								ACC_BIT &= 0xFFFFFFFE;
								SendBuffer[m]=0x80;
								CheckSum=CheckSum+0x84;
							}
							else//if(STEP3>=STEP4)
							{
								if(ACC_BIT&MC_BIT&0x01)
								{
									SendBuffer[m]=0xC1;
									CheckSum=CheckSum+0xC5;
								}
								else//if((ACC_BIT&MC_BIT&0x01)==0)
								{
									SendBuffer[m]=0xC0;
									CheckSum=CheckSum+0xC4;
								}
							}
							break;
						}
						case 0x9F://ORB<=
						{
							if(STEP3<=STEP4)
							{
								ACC_BIT |= 1;
								SendBuffer[m]=0xC1;
								CheckSum=CheckSum+0xC5;
							}
							else//if(STEP3>STEP4)
							{
								SendBuffer[m]=0x80;
								CheckSum=CheckSum+0x84;
							}
							break;
						}
						case 0xA1://ORB>=
						{
							if(STEP3>=STEP4)
							{
								ACC_BIT |= 1;
								SendBuffer[m]=0xC1;
								CheckSum=CheckSum+0xC5;
							}
							else//if(STEP3<STEP4)
							{
								SendBuffer[m]=0x80;
								CheckSum=CheckSum+0x84;
							}
							break;
						}
					}
					m++;
					SendBuffer[m]=0x00;
					m++;
					SendBuffer[m]=STEP3;
					CheckSum=CheckSum+SendBuffer[m];
					m++;
					SendBuffer[m]=STEP4;
					CheckSum=CheckSum+SendBuffer[m];
					m++;
				}
				else//if(enable==0)//指令被跳过
				{
					CheckSum=CheckSum+0x04;
					for(temp=m+0x04;m<temp;m++)
						SendBuffer[m]=0x00;
				}
				addr+=2;
				break;
			}

			case 0xA2://LDD=
			case 0xA3://LDD<=
			case 0xA4://LDD>=
				
			case 0xB5://ANDD=
			case 0xB6://ANDD<=
			case 0xB7://ANDD>=	
			
			case 0xC0://ORD=
			case 0xC1://ORD<=
			case 0xC2://ORD>=
			{
				SendBuffer[m]=0x0A;
				m++;
				if(enable)//指令有执行
				{
					STEP1=PLC_PROG_NEW[(addr+1)];
					STEP2=PLC_PROG_NEW[(addr+2)];
					temp=(STEP0>>4)&0x0F;
					if(temp==0x04)
						STEP3=STEP1;
					else if(temp==0x00)
						STEP3=GET_U32_FROM(STEP1&0xFFFF);
					temp=STEP0&0x0F;
					if(temp==0x04)
						STEP4=STEP2;
					else if(temp==0x00)
						STEP4=GET_U32_FROM(STEP2&0xFFFF);
					switch(STEP0>>24)
					{
						case 0xA2://LDD=
						{
							ACC_BIT<<=1;
							if(STEP3==STEP4)
							{
								ACC_BIT |= 1;
								SendBuffer[m]=0xC1;
								CheckSum=CheckSum+0xCB;
							}
							else//if(STEP3!=STEP4)
							{
								SendBuffer[m]=0x80;
								CheckSum=CheckSum+0x8A;
							}
							break;
						}
						case 0xA3://LDD<=
						{
							ACC_BIT<<=1;
							if(STEP3<=STEP4)
							{
								ACC_BIT |= 1;
								SendBuffer[m]=0xC1;
								CheckSum=CheckSum+0xCB;
							}
							else//if(STEP3>STEP4)
							{
								SendBuffer[m]=0x80;
								CheckSum=CheckSum+0x8A;
							}
							break;
						}
						case 0xA4://LDD>=
						{
							ACC_BIT<<=1;
							if(STEP3>=STEP4)
							{
								ACC_BIT |= 1;
								SendBuffer[m]=0xC1;
								CheckSum=CheckSum+0xCB;
							}
							else//if(STEP3<STEP4)
							{
								SendBuffer[m]=0x80;
								CheckSum=CheckSum+0x8A;
							}
							break;
						}
						case 0xB5://ANDD=
						{
							if(STEP3!=STEP4)
							{
								ACC_BIT &= 0xFFFFFFFE;
								SendBuffer[m]=0x80;
								CheckSum=CheckSum+0x8A;							
							}
							else//if(STEP3==STEP4)
							{
								if(ACC_BIT&MC_BIT&0x01)
								{
									SendBuffer[m]=0xC1;
									CheckSum=CheckSum+0xCB;
								}
								else//if((ACC_BIT&MC_BIT&0x01)==0)
								{
									SendBuffer[m]=0xC0;
									CheckSum=CheckSum+0xCA;
								}
							}
							break;
						}
						case 0xB6://ANDD<=
						{
							if(STEP3>STEP4)
							{
								ACC_BIT &= 0xFFFFFFFE;
								SendBuffer[m]=0x80;
								CheckSum=CheckSum+0x8A;
							}
							else//if(STEP3<=STEP4)
							{
								if(ACC_BIT&MC_BIT&0x01)
								{
									SendBuffer[m]=0xC1;
									CheckSum=CheckSum+0xCB;
								}
								else//if((ACC_BIT&MC_BIT&0x01)==0)
								{
									SendBuffer[m]=0xC0;
									CheckSum=CheckSum+0xCA;
								}
							}
							break;
						}
						case 0xB7://ANDD>=	
						{
							if(STEP3<STEP4)
							{
								ACC_BIT &= 0xFFFFFFFE;	
								SendBuffer[m]=0x80;
								CheckSum=CheckSum+0x8A;
							}
							else//if(STEP3>=STEP4)
							{
								if(ACC_BIT&MC_BIT&0x01)
								{
									SendBuffer[m]=0xC1;
									CheckSum=CheckSum+0xCB;
								}
								else//if((ACC_BIT&MC_BIT&0x01)==0)
								{
									SendBuffer[m]=0xC0;
									CheckSum=CheckSum+0xCA;
								}
							}
							break;
						}
						case 0xC0://ORD=
						{
							if(STEP3==STEP4)
							{
								ACC_BIT |= 1;
								SendBuffer[m]=0xC1;
								CheckSum=CheckSum+0xCB;
							}
							else//if(STEP3!=STEP4)
							{
								SendBuffer[m]=0x80;
								CheckSum=CheckSum+0x8A;
							}
							break;
						}
						case 0xC1://ORD<=
						{
							if(STEP3<=STEP4)
							{
								ACC_BIT |= 1;
								SendBuffer[m]=0xC1;
								CheckSum=CheckSum+0xCB;
							}
							else//if(STEP3>STEP4)
							{
								SendBuffer[m]=0x80;
								CheckSum=CheckSum+0x8A;
							}
							break;
						}
						case 0xC2://ORD>=
						{
							if(STEP3>=STEP4)
							{
								ACC_BIT |= 1;
								SendBuffer[m]=0xC1;
								CheckSum=CheckSum+0xCB;
							}
							else//if(STEP3<STEP4)
							{
								SendBuffer[m]=0x80;
								CheckSum=CheckSum+0x8A;
							}
							break;
						}
					}
					m++;
					SendBuffer[m]=0x00;
					m++;
					
					SendBuffer[m]=STEP3>>24;;
					CheckSum=CheckSum+SendBuffer[m];
					m++;
					SendBuffer[m]=(STEP3>>16)&0xFF;
					CheckSum=CheckSum+SendBuffer[m];
					m++;
					SendBuffer[m]=(STEP3>>8)&0xFF;
					CheckSum=CheckSum+SendBuffer[m];
					m++;
					SendBuffer[m]=STEP3&0xFF;
					CheckSum=CheckSum+SendBuffer[m];
					m++;
					
					SendBuffer[m]=STEP4>>24;
					CheckSum=CheckSum+SendBuffer[m];
					m++;
					SendBuffer[m]=(STEP4>>16)&0xFF;
					CheckSum=CheckSum+SendBuffer[m];
					m++;
					SendBuffer[m]=(STEP4>>8)&0xFF;
					CheckSum=CheckSum+SendBuffer[m];
					m++;
					SendBuffer[m]=STEP4&0xFF;
					CheckSum=CheckSum+SendBuffer[m];
					m++;
				}
				else//if(enable==0)//指令被跳过
				{
					CheckSum=CheckSum+0x0A;
					for(temp=m+0x0A;m<temp;m++)
						SendBuffer[m]=0x00;
				}
				addr+=3;
				break;
			}	
			
			case 0xB1://INC_W
			case 0xB3://DEC_W
			case 0xBE://INV_W
			case 0xEF://SWAP_W//高低字节交换
			{
				SendBuffer[m]=0x04;
				m++;
				if(enable)//指令有执行
				{
					STEP3=STEP0&0xFFFF;
					STEP3=PLC_WORD(STEP3);
					if(ACC_BIT&MC_BIT&0x01)
					{
						SendBuffer[m]=0xC1;
						CheckSum=CheckSum+0xC5;
					}	
					else//if((ACC_BIT&MC_BIT&0x01)==0)
					{
						SendBuffer[m]=0x80;
						CheckSum=CheckSum+0x84;
					}
					m++;
					SendBuffer[m]=0x00;
					m++;
					SendBuffer[m]=STEP3&0xFF;
					CheckSum=CheckSum+SendBuffer[m];
					m++;
					SendBuffer[m]=STEP3>>8;
					CheckSum=CheckSum+SendBuffer[m];
					m++;
				}
				else//if(enable==0)//指令被跳过
				{
					CheckSum=CheckSum+0x04;
					for(temp=m+0x04;m<temp;m++)
						SendBuffer[m]=0x00;
				}
				addr++;
				break;
			}
				
			case 0xB2://INC_DW			
			case 0xB4://DEC_DW
			case 0xBF://INV_DW
			{
				SendBuffer[m]=0x06;
				m++;
				if(enable)//指令有执行
				{
					STEP3=STEP0&0xFFFF;
					STEP3=PLC_DWORD(STEP3);
					if(ACC_BIT&MC_BIT&0x01)
					{
						SendBuffer[m]=0xC1;
						CheckSum=CheckSum+0xC7;
					}	
					else//if((ACC_BIT&MC_BIT&0x01)==0)
					{
						SendBuffer[m]=0x80;
						CheckSum=CheckSum+0x86;
					}
					m++;
					SendBuffer[m]=0x00;
					m++;
					SendBuffer[m]=STEP3&0xFF;
					CheckSum=CheckSum+SendBuffer[m];
					m++;
					SendBuffer[m]=(STEP3>>8)&0xFF;
					CheckSum=CheckSum+SendBuffer[m];
					m++;
					SendBuffer[m]=(STEP3>>16)&0xFF;
					CheckSum=CheckSum+SendBuffer[m];
					m++;
					SendBuffer[m]=STEP3>>24;
					CheckSum=CheckSum+SendBuffer[m];
					m++;
				}
				else//if(enable==0)//指令被跳过
				{
					CheckSum=CheckSum+0x06;
					for(temp=m+0x06;m<temp;m++)
						SendBuffer[m]=0x00;
				}
				addr++;
				break;
			}
				
			case 0xF4://INV_B
			case 0xF5://INC_B
			case 0xF6://DEC_B
			{
				SendBuffer[m]=0x03;
				m++;
				if(enable)//指令有执行
				{
					STEP3=PLCData.BYTE[(STEP0&0xFFFF)];
					if(ACC_BIT&MC_BIT&0x01)
					{
						SendBuffer[m]=0xC1;
						CheckSum=CheckSum+0xC4;
					}	
					else//if((ACC_BIT&MC_BIT&0x01)==0)
					{
						SendBuffer[m]=0x80;
						CheckSum=CheckSum+0x83;
					}
					m++;
					SendBuffer[m]=0x00;
					m++;
					SendBuffer[m]=STEP3;
					CheckSum=CheckSum+SendBuffer[m];
					m++;
				}
				else//if(enable==0)//指令被跳过
				{
					CheckSum=CheckSum+0x03;
					for(temp=m+0x03;m<temp;m++)
						SendBuffer[m]=0x00;
				}
				addr++;
				break;	
			}
			
			case 0xA6://TON接通延时定时器
			case 0xA7://TONR有记忆接通延时定时器
			case 0xA8://CTU
			case 0xA9://CTUD
			{
				SendBuffer[m]=0x06;
				m++;
				if(enable)//指令有执行
				{
					STEP1=PLC_PROG_NEW[(addr+1)];
					STEP2=STEP1>>16;
					STEP1=STEP1&0xFFFF;
					temp=STEP0&0xFF;
					if(temp==0x40)//指定设定值为变量
						STEP3=PLC_WORD(STEP1);
					else if(temp==0x44)//指定设定值为常数
						STEP3=((STEP1&0xFF)<<8)+(STEP1>>8);
					STEP4=PLCData.W.TD[STEP2];
					if(ACC_BIT&MC_BIT&0x01)
					{
						SendBuffer[m]=0xC1;
						CheckSum=CheckSum+0xC7;
					}	
					else//if((ACC_BIT&MC_BIT&0x01)==0)
					{
						SendBuffer[m]=0x80;
						CheckSum=CheckSum+0x86;
					}
					m++;
					SendBuffer[m]=0x00;
					m++;
					SendBuffer[m]=STEP3&0xFF;
					CheckSum=CheckSum+SendBuffer[m];
					m++;
					SendBuffer[m]=STEP3>>8;
					CheckSum=CheckSum+SendBuffer[m];
					m++;
					SendBuffer[m]=STEP4>>8;
					CheckSum=CheckSum+SendBuffer[m];
					m++;
					SendBuffer[m]=STEP4&0xFF;;
					CheckSum=CheckSum+SendBuffer[m];
					m++;
				}
				else//if(enable==0)//指令被跳过
				{
					CheckSum=CheckSum+0x06;
					for(temp=m+0x06;m<temp;m++)
						SendBuffer[m]=0x00;
				}
				addr+=2;
				break;	
			}
					
			case 0xD8://MOV_B//	
			case 0xF1://AND_B
			case 0xF2://OR_B
			case 0xF3://XOR_B
			{
				SendBuffer[m]=0x04;
				m++;
				if(enable)//指令有执行
				{
					STEP1=PLC_PROG_NEW[(addr+1)];
					temp=(STEP0>>16)&0xFF;
					if(temp==0)//源操作数为变量
						STEP3=PLCData.BYTE[STEP1];
					else if(temp==0x40)//源操作数为常数
						STEP3=STEP1;
					STEP4=PLCData.BYTE[(STEP0&0xFFFF)];
					if(ACC_BIT&MC_BIT&0x01)
					{
						SendBuffer[m]=0xC1;
						CheckSum=CheckSum+0xC5;
					}	
					else//if((ACC_BIT&MC_BIT&0x01)==0)
					{
						SendBuffer[m]=0x80;
						CheckSum=CheckSum+0x84;
					}
					m++;
					SendBuffer[m]=0x00;
					m++;
					SendBuffer[m]=STEP3;
					CheckSum=CheckSum+SendBuffer[m];
					m++;
					SendBuffer[m]=STEP4;
					CheckSum=CheckSum+SendBuffer[m];
					m++;
				}
				else//if(enable==0)//指令被跳过
				{
					CheckSum=CheckSum+0x04;
					for(temp=m+0x04;m<temp;m++)
						SendBuffer[m]=0x00;
				}
				addr+=2;
				break;	
			}
			case 0xD9://MOV_W//;
			case 0xB8://AND_W
			case 0xBA://OR_W
			case 0xBC://XOR_W
			{
				SendBuffer[m]=0x06;
				m++;
				if(enable)//指令有执行
				{
					STEP1=PLC_PROG_NEW[(addr+1)];
					temp=(STEP0>>16)&0xFF;
					if(temp==0)//源操作数为变量
						STEP3=PLC_WORD(STEP1);
					else if(temp==0x40)//源操作数为常数
						STEP3=((STEP1&0xFF)<<8)+((STEP1&0xFF00)>>8);
					STEP4=(STEP0&0xFFFF);
					STEP4=PLC_WORD(STEP4);
					if(ACC_BIT&MC_BIT&0x01)
					{
						SendBuffer[m]=0xC1;
						CheckSum=CheckSum+0xC7;
					}	
					else//if((ACC_BIT&MC_BIT&0x01)==0)
					{
						SendBuffer[m]=0x80;
						CheckSum=CheckSum+0x86;
					}
					m++;
					SendBuffer[m]=0x00;
					m++;
					SendBuffer[m]=STEP3&0xFF;
					CheckSum=CheckSum+SendBuffer[m];
					m++;
					SendBuffer[m]=STEP3>>8;
					CheckSum=CheckSum+SendBuffer[m];
					m++;
					SendBuffer[m]=STEP4&0xFF;
					CheckSum=CheckSum+SendBuffer[m];
					m++;
					SendBuffer[m]=STEP4>>8;;
					CheckSum=CheckSum+SendBuffer[m];
					m++;
				}
				else//if(enable==0)//指令被跳过
				{
					CheckSum=CheckSum+0x06;
					for(temp=m+0x06;m<temp;m++)
						SendBuffer[m]=0x00;
				}
				addr+=2;
				break;			
			}
			case 0xDA://MOV_DW//;
			case 0xB9://AND_DW
			case 0xBB://OR_DW
			case 0xBD://XOR_DW
			{
				SendBuffer[m]=0x0A;
				m++;
				if(enable)//指令有执行
				{
					STEP1=PLC_PROG_NEW[(addr+1)];
					temp=(STEP0>>16)&0xFF;
					if(temp==0)//源操作数为变量
						STEP3=PLC_DWORD(STEP1);
					else if(temp==0x40)//源操作数为常数
						STEP3=((STEP1&0xFF)<<24)+((STEP1&0xFF00)<<8)+((STEP1&0xFF0000)>>8)+(STEP1>>24);
					STEP4=(STEP0&0xFFFF);
					STEP4=PLC_DWORD(STEP4);
					if(ACC_BIT&MC_BIT&0x01)
					{
						SendBuffer[m]=0xC1;
						CheckSum=CheckSum+0xCB;
					}	
					else//if((ACC_BIT&MC_BIT&0x01)==0)
					{
						SendBuffer[m]=0x80;
						CheckSum=CheckSum+0x8A;
					}
					m++;
					SendBuffer[m]=0x00;
					m++;
					SendBuffer[m]=STEP3&0xFF;
					CheckSum=CheckSum+SendBuffer[m];
					m++;
					SendBuffer[m]=(STEP3>>8)&0xFF;
					CheckSum=CheckSum+SendBuffer[m];
					m++;
					SendBuffer[m]=(STEP3>>16)&0xFF;
					CheckSum=CheckSum+SendBuffer[m];
					m++;
					SendBuffer[m]=STEP3>>24;
					CheckSum=CheckSum+SendBuffer[m];
					m++;
					SendBuffer[m]=STEP4&0xFF;
					CheckSum=CheckSum+SendBuffer[m];
					m++;
					SendBuffer[m]=(STEP4>>8)&0xFF;
					CheckSum=CheckSum+SendBuffer[m];
					m++;
					SendBuffer[m]=(STEP4>>16)&0xFF;
					CheckSum=CheckSum+SendBuffer[m];
					m++;
					SendBuffer[m]=STEP4>>24;;
					CheckSum=CheckSum+SendBuffer[m];
					m++;
				}
				else//if(enable==0)//指令被跳过
				{
					CheckSum=CheckSum+0x0A;
					for(temp=m+0x0A;m<temp;m++)
						SendBuffer[m]=0x00;
				}
				addr+=2;
				break;			
			}
			case 0xCA://LSCR//装载SCR步//CA 30 01 
			{
				SendBuffer[m]=0x02;
				m++;
				if(enable)//指令有执行
				{
					if(PLCData.W.BIT.BOOL.S[(STEP0&0xFF)>>3]&(1<<(STEP0&0x07)))
					{
						SendBuffer[m]=0xC0;
						CheckSum=CheckSum+0xC2;
						step=1;
					}	
					else//if
					{
						SendBuffer[m]=0x80;
						CheckSum=CheckSum+0x82;
						step=0;
					}
				}
				else//if(enable==0)//指令被跳过
				{
					CheckSum=CheckSum+0x02;
					SendBuffer[m]=0x00;
				}
				m++;
				SendBuffer[m]=0x00;
				m++;
				addr++;
				break;
			}
			case 0xCB://SCRT//SCR步转换//CB 30 01 
			{
				SendBuffer[m]=0x02;
				m++;
				if(enable)//指令有执行
				{
					SendBuffer[m]=0x80;
					CheckSum=CheckSum+0x82;
				}
				else//if(enable==0)//指令被跳过
				{
					CheckSum=CheckSum+0x02;
					SendBuffer[m]=0x00;
				}
				m++;
				SendBuffer[m]=0x00;
				m++;
				addr++;
				break;
			}
			case 0xCC://0xCC-SCRE//SCR步结束//
			{
				SendBuffer[m]=0x02;
				m++;
				if(enable)//指令有执行
				{
					if(step!=0)
					{
						SendBuffer[m]=0xC0;
						CheckSum=CheckSum+0xC2;
					}	
					else//if(step==0)
					{
						SendBuffer[m]=0x80;
						CheckSum=CheckSum+0x82;
					}
				}
				else//if(enable==0)//指令被跳过
				{
					CheckSum=CheckSum+0x02;
					SendBuffer[m]=0x00;
				}
				m++;
				SendBuffer[m]=0x00;
				m++;
				step=0;
				addr++;
				break;
			}
			case 0xD3://JMP LBLn//跳转至标号
			{
				SendBuffer[m]=0x02;
				m++;
				if(enable)//指令有执行
				{
					if(ACC_BIT&MC_BIT&0x01)
					{
						SendBuffer[m]=0x40;
						CheckSum=CheckSum+0x42;
						enable=0;
					}	
					else//if((ACC_BIT&MC_BIT&0x01)==0)
					{
						SendBuffer[m]=0x80;
						CheckSum=CheckSum+0x82;
					}
				}
				else//if(enable==0)//指令被跳过
				{
					CheckSum=CheckSum+0x02;
					SendBuffer[m]=0x00;
				}
				m++;
				SendBuffer[m]=0x00;
				m++;
				addr++;
				break;	
			}
			
			case 0xD5://CALL SBRn//呼叫子程序//CALL SBRn
			{
				SendBuffer[m]=0x02;
				m++;
				if(enable)//指令有执行
				{
					if(ACC_BIT&MC_BIT&0x01)
					{
						SendBuffer[m]=0xC1;
						CheckSum=CheckSum+0xC3;
					}	
					else//if((ACC_BIT&MC_BIT&0x01)==0)
					{
						SendBuffer[m]=0x80;
						CheckSum=CheckSum+0x82;
					}
				}
				else//if(enable==0)//指令被跳过
				{
					CheckSum=CheckSum+0x02;
					SendBuffer[m]=0x00;
				}
				m++;
				SendBuffer[m]=0x00;
				m++;
				addr++;
				break;
			}
			case 0xD4://LBLn//跳转目标标号
			case 0xD6://SBRn//子程序目标入口
			{
				SendBuffer[m]=0x02;
				m++;
				addr++;
				if(PLCData.W.ENABLE.BYTE[(addr>>3)]&(1<<(addr&0x7)))
				{
					enable=1;
					SendBuffer[m]=0xC1;
					CheckSum=CheckSum+0xC3;
				}
				else//if((PLCData.W.ENABLE.BYTE[(addr>>3)]&(1<<(addr&0x7)))==0)
				{
					enable=0;
					SendBuffer[m]=0x00;
					CheckSum=CheckSum+0x02;
				}
				m++;
				SendBuffer[m]=0x00;
				m++;
				break;
			}
			case 0xE8://NEXT(FOR_NEXT)//循环体结束
			{
				SendBuffer[m]=0x02;
				m++;
				addr++;
				if(PLCData.W.ENABLE.BYTE[(addr>>3)]&(1<<(addr&0x7)))
				{
					enable=1;
					SendBuffer[m]=0x80;
					CheckSum=CheckSum+0x82;
				}
				else//if((PLCData.W.ENABLE.BYTE[(addr>>3)]&(1<<(addr&0x7)))==0)
				{
					enable=0;
					SendBuffer[m]=0x00;
					CheckSum=CheckSum+0x02;
				}
				m++;
				SendBuffer[m]=0x00;
				m++;
				break;
			}
			case 0xDC://ALD//ANB//ANS
			case 0xDD://OLD//ORB//ORS				
			case 0xDE://LPS
			case 0xDF://LRD	
			case 0xE0://LPP
			case 0xE1://EU//三菱MEP//	松下DF
			case 0xE2://ED//三菱MEF//	松下DF/
			case 0xE3://NOT//INV
			case 0xE9://RET//子程序无条件返回
			case 0xEA://CRET//子程序条件返回
			{
				SendBuffer[m]=0x02;
				m++;
				if(enable)//指令有执行
				{
					switch(STEP0>>24)
					{
						case 0xDC:ACC_BIT=((ACC_BIT>>1)&ACC_BIT&0X01)|((ACC_BIT>>1)&0xFFFFFFFE);break;//ALD//ANB//ANS
						case 0xDD:ACC_BIT=(ACC_BIT&0x01)|(ACC_BIT>>1);							break;//OLD//ORB//ORS				
						case 0xDE:STACK=(STACK<<1)|(ACC_BIT&0x01);								break;//LPS
						case 0xDF:ACC_BIT=(ACC_BIT&0xFFFFFFFE)|(STACK&0x01);					break;//LRD	
						case 0xE0:ACC_BIT=(ACC_BIT&0xFFFFFFFE)|(STACK&0x01);STACK >>= 1;		break;//LPP
						case 0xE1:ACC_BIT&=0xFFFFFFFE;											break;//EU//三菱MEP//	松下DF
						case 0xE2:ACC_BIT&=0xFFFFFFFE;											break;//ED//三菱MEF//	松下DF/
						case 0xE3:ACC_BIT=(ACC_BIT&0xFFFFFFFE)|(~ACC_BIT&0x01);                 break;//NOT//INV
					}
					if(ACC_BIT&0x01)
					{
						SendBuffer[m]=0xC1;
						CheckSum=CheckSum+0xC3;
					}	
					else//if((ACC_BIT&0x01)==0)
					{
						SendBuffer[m]=0x80;
						CheckSum=CheckSum+0x82;
					}
				}
				else
				{
					SendBuffer[m]=0x00;
					CheckSum=CheckSum+0x02;
				}
				m++;
				SendBuffer[m]=0x00;
				m++;
				addr++;
				break;
			}
			
			case 0xFE:
			{
				switch((STEP0>>16)&0xFF)
				{
					case 0x0F://TOF关断延时定时器	//FE0F
					case 0x10://CTD					//FE10
					{
						SendBuffer[m]=0x06;
						m++;
						if(enable)//指令有执行
						{
							STEP1=PLC_PROG_NEW[(addr+1)];
							STEP2=STEP1>>16;
							STEP1=STEP1&0xFFFF;
							temp=STEP0&0xFF;
							if(temp==0x40)//指定设定值为变量
								STEP3=PLC_WORD(STEP1);
							else if(temp==0x44)//指定设定值为常数
								STEP3=((STEP1&0xFF)<<8)+(STEP1>>8);
							STEP4=PLCData.W.TD[STEP2];
							if(ACC_BIT&MC_BIT&0x01)
							{
								SendBuffer[m]=0xC1;
								CheckSum=CheckSum+0xC7;
							}	
							else//if((ACC_BIT&MC_BIT&0x01)==0)
							{
								SendBuffer[m]=0x80;
								CheckSum=CheckSum+0x86;
							}
							m++;
							SendBuffer[m]=0x00;
							m++;
							SendBuffer[m]=STEP3&0xFF;
							CheckSum=CheckSum+SendBuffer[m];
							m++;
							SendBuffer[m]=STEP3>>8;
							CheckSum=CheckSum+SendBuffer[m];
							m++;
							SendBuffer[m]=STEP4>>8;
							CheckSum=CheckSum+SendBuffer[m];
							m++;
							SendBuffer[m]=STEP4&0xFF;;
							CheckSum=CheckSum+SendBuffer[m];
							m++;
						}
						else//if(enable==0)//指令被跳过
						{
							CheckSum=CheckSum+0x06;
							for(temp=m+0x06;m<temp;m++)
								SendBuffer[m]=0x00;
						}
						addr=addr+2;
						break;
					}
					
				
					case 0x1F://FE1F-SET_BIT
					case 0x20://FE20-SETI_Q
					case 0x21://FE21-RST_BIT
					case 0x22://FE22-RSTI_Q
					{
						SendBuffer[m]=0x03;
						m++;
						if(enable)//指令有执行
						{
							if(ACC_BIT&MC_BIT&0x01)
							{
								SendBuffer[m]=0xC1;
								CheckSum=CheckSum+0xC7;
							}
							else//if((ACC_BIT&MC_BIT&0x01)==0)
							{
								SendBuffer[m]=0x80;
								CheckSum=CheckSum+0x86;
							}
							m++;
							SendBuffer[m]=0x00;
							m++;
							SendBuffer[m]=0x03;
							m++;
						}
						else//if(enable==0)//指令被跳过
						{
							CheckSum=CheckSum+0x03;
							for(temp=m+0x03;m<temp;m++)
								SendBuffer[m]=0x00;
						}
						addr+=2;
						break;
					}
					case 0x46://LDB<>
					case 0x47://LDB<
					case 0x48://LDB>

					case 0x49://ANDB<>
					case 0x4A://ANDB<
					case 0x4B://ANDB>

					case 0x4C://ORB<>
					case 0x4D://ORB<
					case 0x4E://ORB>
					{
						SendBuffer[m]=0x04;
						m++;
						if(enable)//指令有执行
						{
							STEP1=PLC_PROG_NEW[(addr+1)];
							temp=(STEP0>>4)&0x0F;
							if(temp==0x04)
								STEP3=STEP1>>16;
							else if(temp==0x00)
								STEP3=PLCData.BYTE[(STEP1>>16)];
							temp=STEP0&0x0F;
							if(temp==0x04)
								STEP4=STEP1&0xFFFF;
							else if(temp==0x00)
								STEP4=PLCData.BYTE[(STEP1&0xFFFF)];
							switch((STEP0>>16)&0xFF)
							{
								case 0x46://LDB<>
								{
									ACC_BIT<<=1;
									if(STEP3!=STEP4)
									{
										ACC_BIT |= 1;
										SendBuffer[m]=0xC1;
										CheckSum=CheckSum+0xC5;
									}
									else//if(STEP3==STEP4)
									{
										SendBuffer[m]=0x80;
										CheckSum=CheckSum+0x84;
									}
									break;
								}
								case 0x47://LDB<
								{
									ACC_BIT<<=1;
									if(STEP3<STEP4)
									{
										ACC_BIT |= 1;
										SendBuffer[m]=0xC1;
										CheckSum=CheckSum+0xC5;
									}
									else//if(STEP3>=STEP4)
									{
										SendBuffer[m]=0x80;
										CheckSum=CheckSum+0x84;
									}
									break;
								}
								case 0x48://LDB>
								{
									ACC_BIT<<=1;
									if(STEP3>STEP4)
									{
										ACC_BIT |= 1;
										SendBuffer[m]=0xC1;
										CheckSum=CheckSum+0xC5;
									}
									else//if(STEP3<=STEP4)
									{
										SendBuffer[m]=0x80;
										CheckSum=CheckSum+0x84;
									}
									break;
								}
								case 0x49://ANDB<>
								{
									if(STEP3==STEP4)
									{
										ACC_BIT &= 0xFFFFFFFE;	
										SendBuffer[m]=0x80;
										CheckSum=CheckSum+0x84;
									}
									else//if(STEP3!=STEP4)
									{
										if(ACC_BIT&MC_BIT&0x01)
										{
											SendBuffer[m]=0xC1;
											CheckSum=CheckSum+0xC5;
										}	
										else//if((ACC_BIT&MC_BIT&0x01)==0)
										{
											SendBuffer[m]=0xC0;
											CheckSum=CheckSum+0xC4;
										}
									}
									break;
								}
								case 0x4A://ANDB<
								{
									if(STEP3>=STEP4)
									{
										ACC_BIT &= 0xFFFFFFFE;	
										SendBuffer[m]=0x80;
										CheckSum=CheckSum+0x84;
									}
									else//if(STEP3<STEP4)
									{
										if(ACC_BIT&MC_BIT&0x01)
										{
											SendBuffer[m]=0xC1;
											CheckSum=CheckSum+0xC5;
										}	
										else//if((ACC_BIT&MC_BIT&0x01)==0)
										{
											SendBuffer[m]=0xC0;
											CheckSum=CheckSum+0xC4;
										}
									}
									break;
								}
								case 0x4B://ANDB>
								{
									if(STEP3<=STEP4)
									{
										ACC_BIT &= 0xFFFFFFFE;	
										SendBuffer[m]=0x80;
										CheckSum=CheckSum+0x84;
									}
									else//if(STEP3>STEP4)
									{
										if(ACC_BIT&MC_BIT&0x01)
										{
											SendBuffer[m]=0xC1;
											CheckSum=CheckSum+0xC5;
										}	
										else//if((ACC_BIT&MC_BIT&0x01)==0)
										{
											SendBuffer[m]=0xC0;
											CheckSum=CheckSum+0xC4;
										}
									}
									break;
								}
								case 0x4C://ORB<>
								{
									if(STEP3!=STEP4)
									{
										ACC_BIT |= 1;
										SendBuffer[m]=0xC1;
										CheckSum=CheckSum+0xC5;
									}
									else//if(STEP3==STEP4)
									{
										SendBuffer[m]=0x80;
										CheckSum=CheckSum+0x84;
									}
									break;
								}
								case 0x4D://ORB<
								{
									if(STEP3<STEP4)
									{
										ACC_BIT |= 1;
										SendBuffer[m]=0xC1;
										CheckSum=CheckSum+0xC5;
									}
									else//if(STEP3>=STEP4)
									{
										SendBuffer[m]=0x80;
										CheckSum=CheckSum+0x84;
									}
									break;
								}
								case 0x4E://ORB>
								{
									if(STEP3>STEP4)
									{
										ACC_BIT |= 1;
										SendBuffer[m]=0xC1;
										CheckSum=CheckSum+0xC5;
									}
									else//if(STEP3<=STEP4)
									{
										SendBuffer[m]=0x80;
										CheckSum=CheckSum+0x84;
									}
									break;
								}
							}
							m++;
							SendBuffer[m]=0x00;
							m++;
							SendBuffer[m]=STEP3;
							CheckSum=CheckSum+SendBuffer[m];
							m++;
							SendBuffer[m]=STEP4;
							CheckSum=CheckSum+SendBuffer[m];
							m++;
						}
						else//if(enable==0)//指令被跳过
						{
							CheckSum=CheckSum+0x04;
							for(temp=m+0x04;m<temp;m++)
								SendBuffer[m]=0x00;
						}
						addr=addr+2;
						break;
					}	

					case 0x4F://LDW<>
					case 0x50://LDW<
					case 0x51://LDW>

					case 0x52://ANDW<>
					case 0x53://ANDW<
					case 0x54://ANDW>

					case 0x55://ORW<>
					case 0x56://ORW<
					case 0x57://ORW>
					{	
						SendBuffer[m]=0x06;
						m++;
						if(enable)//指令有执行
						{
							STEP1=PLC_PROG_NEW[(addr+1)];
							temp=(STEP0>>4)&0x0F;
							if(temp==0x04)
								STEP3=STEP1>>16;
							else if(temp==0x00)
								STEP3=GET_U16_FROM(STEP1>>16);
							temp=STEP0&0x0F;
							if(temp==0x04)
								STEP4=STEP1&0xFFFF;
							else if(temp==0x00)
								STEP4=GET_U16_FROM(STEP1&0xFFFF);
							switch((STEP0>>16)&0xFF)
							{
								case 0x4F://LDW<>
								{
									ACC_BIT<<=1;
									if(STEP3!=STEP4)
									{
										ACC_BIT |= 1;	
										SendBuffer[m]=0xC1;
										CheckSum=CheckSum+0xC7;
									}
									else//if(STEP3==STEP4)
									{
										SendBuffer[m]=0x80;
										CheckSum=CheckSum+0x86;
									}
									break;
								}
								case 0x50://LDW<
								{
									ACC_BIT<<=1;
									if(STEP3<STEP4)
									{
										ACC_BIT |= 1;
										SendBuffer[m]=0xC1;
										CheckSum=CheckSum+0xC7;
									}
									else//if(STEP3>=STEP4)
									{
										SendBuffer[m]=0x80;
										CheckSum=CheckSum+0x86;
									}
									break;
								}
								case 0x51://LDW>
								{
									ACC_BIT<<=1;
									if(STEP3>STEP4)
									{
										ACC_BIT |= 1;
										SendBuffer[m]=0xC1;
										CheckSum=CheckSum+0xC7;									
									}
									else//if(STEP3<=STEP4)
									{
										SendBuffer[m]=0x80;
										CheckSum=CheckSum+0x86;
									}
									break;
								}
								case 0x52://ANDW<>
								{
									if(STEP3==STEP4)
									{
										ACC_BIT &= 0xFFFFFFFE;	
										SendBuffer[m]=0x80;
										CheckSum=CheckSum+0x86;
									}
									else//if(STEP3!=STEP4)
									{
										if(ACC_BIT&MC_BIT&0x01)
										{
											SendBuffer[m]=0xC1;
											CheckSum=CheckSum+0xC7;
										}	
										else//if((ACC_BIT&MC_BIT&0x01)==0)
										{
											SendBuffer[m]=0xC0;
											CheckSum=CheckSum+0xC6;
										}
									}
									break;
								}
								case 0x53://ANDW<
								{
									if(STEP3>=STEP4)
									{
										ACC_BIT &= 0xFFFFFFFE;	
										SendBuffer[m]=0x80;
										CheckSum=CheckSum+0x86;
									}
									else//if(STEP3<STEP4)
									{
										if(ACC_BIT&MC_BIT&0x01)
										{
											SendBuffer[m]=0xC1;
											CheckSum=CheckSum+0xC7;
										}	
										else//if((ACC_BIT&MC_BIT&0x01)==0)
										{
											SendBuffer[m]=0xC0;
											CheckSum=CheckSum+0xC6;
										}
									}
									break;
								}
								case 0x54://ANDW>
								{
									if(STEP3<=STEP4)
									{
										ACC_BIT &= 0xFFFFFFFE;	
										SendBuffer[m]=0x80;
										CheckSum=CheckSum+0x86;
									}
									else//if(STEP3>STEP4)
									{
										if(ACC_BIT&MC_BIT&0x01)
										{
											SendBuffer[m]=0xC1;
											CheckSum=CheckSum+0xC7;
										}	
										else//if((ACC_BIT&MC_BIT&0x01)==0)
										{
											SendBuffer[m]=0xC0;
											CheckSum=CheckSum+0xC6;
										}
									}
									break;
								}
								case 0x55://ORW<>
								{
									if(STEP3!=STEP4)
									{
										ACC_BIT |= 1;
										SendBuffer[m]=0xC1;
										CheckSum=CheckSum+0xC7;
									}
									else//if(STEP3==STEP4)
									{
										SendBuffer[m]=0x80;
										CheckSum=CheckSum+0x86;
									}
									break;
								}
								case 0x56://ORW<
								{
									if(STEP3<STEP4)
									{
										ACC_BIT |= 1;
										SendBuffer[m]=0xC1;
										CheckSum=CheckSum+0xC7;
									}
									else//if(STEP3>=STEP4)
									{
										SendBuffer[m]=0x80;
										CheckSum=CheckSum+0x86;
									}
									break;
								}
								case 0x57://ORW>
								{
									if(STEP3>STEP4)
									{
										ACC_BIT |= 1;
										SendBuffer[m]=0xC1;
										CheckSum=CheckSum+0xC7;
									}
									else//if(STEP3<=STEP4)
									{
										SendBuffer[m]=0x80;
										CheckSum=CheckSum+0x86;
									}
								}
								break;
							}
							m++;
							SendBuffer[m]=0x00;
							m++;
							SendBuffer[m]=STEP3>>8;
							CheckSum=CheckSum+SendBuffer[m];
							m++;
							SendBuffer[m]=STEP3&0xFF;
							CheckSum=CheckSum+SendBuffer[m];
							m++;
							
							SendBuffer[m]=STEP4>>8;;
							CheckSum=CheckSum+SendBuffer[m];
							m++;
							SendBuffer[m]=STEP4&0xFF;
							CheckSum=CheckSum+SendBuffer[m];
							m++;
						}
						else//if(enable==0)//指令被跳过
						{
							CheckSum=CheckSum+0x06;
							for(temp=m+0x06;m<temp;m++)
								SendBuffer[m]=0x00;
						}
						addr+=2;
						break;
					}	

					case 0x58://LDD<>
					case 0x59://LDD<
					case 0x5A://LDD>

					case 0x5B://ANDD<>
					case 0x5C://ANDD<
					case 0x5D://ANDD>

					case 0x5E://ORD<>
					case 0x5F://ORD<
					case 0x60://ORD>						
					{
						SendBuffer[m]=0x0A;
						m++;
						if(enable)//指令有执行
						{
							STEP1=PLC_PROG_NEW[(addr+1)];
							STEP2=PLC_PROG_NEW[(addr+2)];
							temp=(STEP0>>4)&0x0F;
							if(temp==0x04)
								STEP3=STEP1;
							else if(temp==0x00)
								STEP3=GET_U32_FROM(STEP1&0xFFFF);
							temp=STEP0&0x0F;
							if(temp==0x04)
								STEP4=STEP2;
							else if(temp==0x00)
								STEP4=GET_U32_FROM(STEP2&0xFFFF);
							switch((STEP0>>16)&0xFF)
							{
								case 0x58://LDD<>
								{
									ACC_BIT<<=1;
									if(STEP3!=STEP4)
									{
										ACC_BIT |= 1;
										SendBuffer[m]=0xC1;
										CheckSum=CheckSum+0xCB;
									}
									else//if(STEP3==STEP4)
									{
										SendBuffer[m]=0x80;
										CheckSum=CheckSum+0x8A;
									}
									break;
								}
								case 0x59://LDD<
								{
									ACC_BIT<<=1;
									if(STEP3<STEP4)
									{
										ACC_BIT |= 1;
										SendBuffer[m]=0xC1;
										CheckSum=CheckSum+0xCB;
									}
									else//if(STEP3>=STEP4)
									{
										SendBuffer[m]=0x80;
										CheckSum=CheckSum+0x8A;
									}
									break;
								}
								case 0x5A://LDD>
								{
									ACC_BIT<<=1;
									if(STEP3>STEP4)
									{
										ACC_BIT |= 1;
										SendBuffer[m]=0xC1;
										CheckSum=CheckSum+0xCB;
									}
									else//if(STEP3<=STEP4)
									{
										SendBuffer[m]=0x80;
										CheckSum=CheckSum+0x8A;
									}
									break;
								}
								case 0x5B://ANDD<>
								{
									if(STEP3==STEP4)
									{
										ACC_BIT &= 0xFFFFFFFE;	
										SendBuffer[m]=0x80;
										CheckSum=CheckSum+0x8A;
									}
									else//if(STEP3!=STEP4)
									{
										if(ACC_BIT&MC_BIT&0x01)
										{
											SendBuffer[m]=0xC1;
											CheckSum=CheckSum+0xCB;
										}	
										else//if((ACC_BIT&MC_BIT&0x01)==0)
										{
											SendBuffer[m]=0xC0;
											CheckSum=CheckSum+0xCA;
										}
									}
									break;
								}
								case 0x5C://ANDD<
								{
									if(STEP3>=STEP4)
									{
										ACC_BIT &= 0xFFFFFFFE;	
										SendBuffer[m]=0x80;
										CheckSum=CheckSum+0x8A;
									}
									else//if(STEP3<STEP4)
									{
										if(ACC_BIT&MC_BIT&0x01)
										{
											SendBuffer[m]=0xC1;
											CheckSum=CheckSum+0xCB;
										}	
										else//if((ACC_BIT&MC_BIT&0x01)==0)
										{
											SendBuffer[m]=0xC0;
											CheckSum=CheckSum+0xCA;
										}
									}
									break;
								}
								case 0x5D://ANDD>
								{
									if(STEP3<=STEP4)
									{
										ACC_BIT &= 0xFFFFFFFE;
										SendBuffer[m]=0x80;
										CheckSum=CheckSum+0x8A;									
									}
									else//if(STEP3>STEP4)
									{
										if(ACC_BIT&MC_BIT&0x01)
										{
											SendBuffer[m]=0xC1;
											CheckSum=CheckSum+0xCB;
										}	
										else//if((ACC_BIT&MC_BIT&0x01)==0)
										{
											SendBuffer[m]=0xC0;
											CheckSum=CheckSum+0xCA;
										}
									}
									break;
								}
								case 0x5E://ORD<>
								{
									if(STEP3!=STEP4)
									{
										ACC_BIT |= 1;
										SendBuffer[m]=0xC1;
										CheckSum=CheckSum+0xCB;
									}
									else//if(STEP3==STEP4)
									{
										SendBuffer[m]=0x80;
										CheckSum=CheckSum+0x8A;
									}
									break;
								}
								case 0x5F://ORD<
								{
									if(STEP3<STEP4)
									{
										ACC_BIT |= 1;
										SendBuffer[m]=0xC1;
										CheckSum=CheckSum+0xCB;
									}
									else//if(STEP3>=STEP4)
									{
										SendBuffer[m]=0x80;
										CheckSum=CheckSum+0x8A;
									}
									break;
								}
								case 0x60://ORD>
								{
									if(STEP3>STEP4)
									{
										ACC_BIT |= 1;
										SendBuffer[m]=0xC1;
										CheckSum=CheckSum+0xCB;
									}
									else//if(STEP3<=STEP4)
									{
										SendBuffer[m]=0x80;
										CheckSum=CheckSum+0x8A;
									}
									break;
								}
							}
							
							
							
							m++;
							SendBuffer[m]=0x00;
							m++;
							
							SendBuffer[m]=STEP3>>24;;
							CheckSum=CheckSum+SendBuffer[m];
							m++;
							SendBuffer[m]=(STEP3>>16)&0xFF;
							CheckSum=CheckSum+SendBuffer[m];
							m++;
							SendBuffer[m]=(STEP3>>8)&0xFF;
							CheckSum=CheckSum+SendBuffer[m];
							m++;
							SendBuffer[m]=STEP3&0xFF;
							CheckSum=CheckSum+SendBuffer[m];
							m++;
							
							SendBuffer[m]=STEP4>>24;
							CheckSum=CheckSum+SendBuffer[m];
							m++;
							SendBuffer[m]=(STEP4>>16)&0xFF;
							CheckSum=CheckSum+SendBuffer[m];
							m++;
							SendBuffer[m]=(STEP4>>8)&0xFF;
							CheckSum=CheckSum+SendBuffer[m];
							m++;
							SendBuffer[m]=STEP4&0xFF;
							CheckSum=CheckSum+SendBuffer[m];
							m++;
						}
						else//if(enable==0)//指令被跳过
						{
							CheckSum=CheckSum+0x0A;
							for(temp=m+0x0A;m<temp;m++)
								SendBuffer[m]=0x00;
						}
						addr+=3;
						break;
					}	
					case 0x16://FE16//FOR(NEXT)
					{
						SendBuffer[m]=0x08;
						m++;
						if(enable)//指令有执行
						{
							STEP1=PLC_PROG_NEW[(addr+1)];
							STEP2=PLC_PROG_NEW[(addr+2)];
							STEP3=STEP0&0xFFFF;
							STEP3=PLC_WORD(STEP3);
							if((STEP1>>16)==0x44)
								STEP1=((STEP1&0xFF)<<8)+((STEP1&0xFF00)>>8);
							else if((STEP1>>16)==0x00)
								STEP1=PLC_WORD(STEP1);
							if((STEP2>>16)==0x44)
								STEP2=((STEP2&0xFF)<<8)+((STEP2&0xFF00)>>8);
							else if((STEP2>>16)==0x00)
								STEP2=PLC_WORD(STEP2);
							if(ACC_BIT&MC_BIT&0x01)
							{
								SendBuffer[m]=0xC1;
								CheckSum=CheckSum+0xC9;
							}
							else//if((ACC_BIT&MC_BIT&0x01)==0)
							{
								SendBuffer[m]=0x00;
								CheckSum=CheckSum+0x08;
								enable=0;
							}
							m++;
							SendBuffer[m]=0x00;
							m++;
							
							SendBuffer[m]=STEP3&0xFF;
							CheckSum=CheckSum+SendBuffer[m];
							m++;
							SendBuffer[m]=STEP3>>8;
							CheckSum=CheckSum+SendBuffer[m];
							m++;
							
							SendBuffer[m]=STEP1&0xFF;
							CheckSum=CheckSum+SendBuffer[m];
							m++;
							SendBuffer[m]=STEP1>>8;
							CheckSum=CheckSum+SendBuffer[m];
							m++;
							
							SendBuffer[m]=STEP2&0xFF;
							CheckSum=CheckSum+SendBuffer[m];
							m++;
							SendBuffer[m]=STEP2>>8;
							CheckSum=CheckSum+SendBuffer[m];
							m++;							
						}
						else//if(enable==0)//指令被跳过
						{
							CheckSum=CheckSum+0x08;
							for(temp=m+0x08;m<temp;m++)
								SendBuffer[m]=0x00;
						}
						addr+=3;
						break;
					}
				}
				break;
			}
			default:while(1);
		}
	}
	
	SendBuffer[0]=SendBuffer[1]=m-0x03;
	SendBuffer[2]=0x68;
	SendBuffer[3]=0x00;
	SendBuffer[4]=0x02;////2+8=A+32=3C+7=43+C=4F+01=50+12=62+8=6A+12=7C+88=4+11=15+FF+9=1D+1=1E+
	SendBuffer[5]=0x08;
	SendBuffer[6]=0x32;
	SendBuffer[7]=0x07;
	SendBuffer[8]=0x00;
	SendBuffer[9]=0x00;
	SendBuffer[0x0A]=ReceiveBufferLast[0x0B];
	SendBuffer[0x0B]=ReceiveBufferLast[0x0C];
	SendBuffer[0x0C]=0x00;
	SendBuffer[0x0D]=0x0C;
	SendBuffer[0x0E]=0x00;
	SendBuffer[0x0F]=m-0x1C;
	SendBuffer[0x10]=0x00;
	SendBuffer[0x11]=0x01;
	SendBuffer[0x12]=0x12;
	SendBuffer[0x13]=0x08;
	SendBuffer[0x14]=0x12;
	SendBuffer[0x15]=0x88;
	SendBuffer[0x16]=0x11;
	SendBuffer[0x17]=0x00;
	SendBuffer[0x18]=0x00;
	SendBuffer[0x19]=0x00;
	SendBuffer[0x1A]=0x00;
	SendBuffer[0x1B]=0x00;
	SendBuffer[0x1C]=0xFF;
	SendBuffer[0x1D]=0x09;
	SendBuffer[0x1E]=0x00;
	SendBuffer[0x1F]=m-0x20;
	SendBuffer[0x20]=0x00;
	SendBuffer[0x21]=0x00;
	SendBuffer[0x22]=0x00;
	SendBuffer[0x23]=0x01;
	
	CheckSum=CheckSum+0x1E +SendBuffer[0x0A]+SendBuffer[0x0B]+SendBuffer[0x0F]+SendBuffer[0x1F];
	SendBuffer[m]=CheckSum;
	SendBuffer[m+1]=0x16;
	USART1_DR=0x68;
	SendRemain=m+2;
}



void UartProcessOK(void)
{
	vu8 CheckSum;
	vu16 k;
	vu16 m;
	vu16 n;
	vu16 h;
	vu16 length1;
	vu16 shu;
	vu16 qishi;
	vu32 pianyi;
	vu32 STEP0;

	if(ReceiveBuffer[3]==0x49)
	{
		USART1_DR=0x10;
		SendBuffer[0]=0x00;
		CheckSum=SendBuffer[0];
		SendBuffer[1]=0x02;
		CheckSum += SendBuffer[1];
		SendBuffer[2]=0x00;
		CheckSum += SendBuffer[2];
		SendBuffer[3]=CheckSum;
		SendBuffer[4]=0x16;
		SendRemain=5;
	}
	else if((ReceiveBuffer[3]==0x5C)||(ReceiveBuffer[3]==0x6C)||(ReceiveBuffer[3]==0x7C))
	{
		if(PpiTime>0)
		{
			CheckSum=0;
			if(ReceiveBufferLast[8]==0x01)
			{
				if((ReceiveBufferLast[0x0B]==0xCC)&&(ReceiveBufferLast[0x0C]==0xC1))
				{
					for(k=0;k<0x1C;k++)
						SendBuffer[k]=CCC1_68H17H[k+1];
					USART1_DR=0x68;
					SendRemain=0x1C;
				}
				else if(ReceiveBufferLast[0x10]==0x00)
				{
					switch(ReceiveBufferLast[0x11])
					{
						case 0x04:
						{
							if(ReceiveBufferLast[0x01]==(ReceiveBufferLast[0x0E]+0x0D))
							{
								shu=ReceiveBufferLast[0x12];
								qishi=0x13;
								m=0x14;						
								while(shu--)
								{
									length1=ReceiveBufferLast[qishi+0x05];
									n=ReceiveBufferLast[qishi+0x08];
									pianyi=(ReceiveBufferLast[qishi+0x09]<<16)+(ReceiveBufferLast[qishi+0x0A]<<8)+ReceiveBufferLast[qishi+0x0B];
									SendBuffer[m]=0xFF;//m=0x14&
									m++;
									CheckSum=CheckSum+0xFF;
									k=ReceiveBufferLast[qishi+0x03];
									if(k==0x04)
										length1=length1<<1;//length1=length1*2;
									else if(k==0x06)
										length1=length1<<2;//length1=length1*4;
									if((k==0x02)||(k==0x04)||(k==0x06))//数据读取格式为byte或word或double word，多字节连续
									{
										SendBuffer[m]=0x04;//m=0x15&
										m++;
										CheckSum=CheckSum+0x04;
											
										pianyi=pianyi>>3;
										k=length1<<3;//k=length1*8
										SendBuffer[m]=k>>8;//m=0x16&
										CheckSum=CheckSum+SendBuffer[m];
										m++;
										SendBuffer[m]=k&0xFF;//m=0x17&
										CheckSum=CheckSum+SendBuffer[m];
										m++;
										
										if(n==0x03)//系统块区
										{
											for(h=0;h<length1;h++)
											{
												if((h+pianyi)==0x01E3)//0x0F18/8=0x01E3
												{
													SendBuffer[m]=PlcStatus;
													CheckSum=CheckSum+SendBuffer[m];
													m++;
												}
												else if((h+pianyi)==0xBB)//0x05D0/8=0xBA
												{
													PassWordFlag=0;
													SendBuffer[m]=PLC_SYS2[n+0x9A];//n=0x03//n+0x9A=0x9D
													CheckSum=CheckSum+SendBuffer[m];
													m++;
												}
												else
												{
													SendBuffer[m]=PLC_SYS1[h+pianyi];//m=0x18&
													CheckSum=CheckSum+SendBuffer[m];
													m++;
												}
											}
										}
										else//if((n==0x04)||(n==0x05)||(n==0x06)||(n==0x07)||(n==0x1E)||(n==0x1F)||(n==0x81)||(n==0x82)||(n==0x83)||(n==0x84))
										{
											n=AddressBaseFrom(n)+pianyi;
											for(h=0;h<length1;h++)
											{
												SendBuffer[m]=PLC_BYTE(n);
												CheckSum=CheckSum+SendBuffer[m];
												m++;
												n++;
											}
										}
										if(((length1&0x01)==1)&&(shu>=0x01))
										{
											SendBuffer[m]=0;
											m++;
										}
									}
									else if(k==0x01)//数据读取格式为bit，一个字节
									{
										SendBuffer[m]=0x03;
										m++;
										SendBuffer[m]=0x00;
										m++;
										SendBuffer[m]=0x01;
										m++;
										n=AddressBaseFrom(n)+(pianyi>>3);
										h=pianyi&0x07;
										if(PLC_BYTE(n)&(1<<h))
										{
											SendBuffer[m]=0x01;
											CheckSum=CheckSum+0x05;
										}
										else//if((PLC_BYTE(n)&(1<<h))==0)
										{
											SendBuffer[m]=0x00;
											CheckSum=CheckSum+0x04;
										}
										m++;
										if(shu>=0x01)
										{
											SendBuffer[m]=0;
											m++;
										}
									}
													
									else if((k==0x1E)||(k==0x1F))//数据读取格式为C计数器、T定时器
									{ 
										n=pianyi>>3;
										h=pianyi&0x07;
										SendBuffer[m]=0x09;
										m++;
										SendBuffer[m]=0x00;
										m++;
										if(k==0x1E)
										{
											SendBuffer[m]=0x03;
											m++;
											CheckSum=CheckSum+0x0C;
											if(PLCData.W.BIT.BOOL.C[n]&(1<<h))
											{
												SendBuffer[m]=0x02;
												CheckSum=CheckSum+0x02;
											}
											else//if((PLC_BYTE(n)&(1<<h))==0)
												SendBuffer[m]=0x00;
											m++;
											SendBuffer[m]=PLCData.W.CD[pianyi]>>8;
											CheckSum=CheckSum+SendBuffer[m];
											m++;
											SendBuffer[m]=PLCData.W.CD[pianyi]&0xFF;
											CheckSum=CheckSum+SendBuffer[m];
											m++;
										}
										else//if(k==0x1F)
										{
											SendBuffer[m]=0x05;
											m++;
											CheckSum=CheckSum+0x0E;
											if(PLCData.W.BIT.BOOL.T[n]&(1<<h))
											{
												SendBuffer[m]=0x02;
												CheckSum=CheckSum+0x02;
											}
											else//if((PLC_BYTE(n)&(1<<h))==0)
												SendBuffer[m]=0x00;
											m++;
											SendBuffer[m]=0x00;
											m++;
											SendBuffer[m]=0x00;
											m++;
											SendBuffer[m]=PLCData.W.TD[pianyi]>>8;
											CheckSum=CheckSum+SendBuffer[m];
											m++;
											SendBuffer[m]=PLCData.W.TD[pianyi]&0xFF;
											CheckSum=CheckSum+SendBuffer[m];
											m++;
										}
										if(shu>=0x01)
										{
											SendBuffer[m]=0;
											m++;
										}
									}
									qishi=qishi+0x0C;
								}
								
								SendBuffer[0]=SendBuffer[1]=m-0x03;
								SendBuffer[2]=0x68;
								SendBuffer[3]=0x00;
								SendBuffer[4]=0x02;
								SendBuffer[5]=0x08;
								SendBuffer[6]=0x32;
								SendBuffer[7]=0x03;
								SendBuffer[8]=0x00;
								SendBuffer[9]=0x00;
								SendBuffer[0x0A]=ReceiveBufferLast[0x0B];
								SendBuffer[0x0B]=ReceiveBufferLast[0x0C];
								SendBuffer[0x0C]=0x00;
								SendBuffer[0x0D]=0x02;
								SendBuffer[0x0E]=0x00;
								SendBuffer[0x0F]=m-0x14;
								SendBuffer[0x10]=0x00;
								SendBuffer[0x11]=0x00;
								SendBuffer[0x12]=0x04;
								SendBuffer[0x13]=ReceiveBufferLast[0x12];
								
								CheckSum=CheckSum+0x02+0x08+0x32+0x03+0x02+0x04+SendBuffer[0x0A]+SendBuffer[0x0B]+SendBuffer[0x0F]+SendBuffer[0x13];
								
								SendBuffer[m]=CheckSum;
								SendBuffer[m+1]=0x16;
								USART1_DR=0x68;
								SendRemain=m+2;
							}
							break;
						}
						
						case 0x1A://即将下载程序
						{
							if((ReceiveBufferLast[0x01]==0x2D)&&(ReceiveBufferLast[0x0E]==0x20))
							{
								k=0x9D;
								if((PLC_SYS2[k]==0x01)||(PassWordFlag!=0))//
								{
									if(PlcCommStatus==0x00)
									{
										PlcCommStatus=0x1A;
										SendFill(Reply1AHFor13H_10H,0x14);
									}
									else if(PlcCommStatus==0x1A)
									{
										IAPCount=0;
										if(ReceiveBufferLast[0x1C]==0x38)
										{
											PlcCommStatus=0x38;
											IAPAddress=(u32)PLC_PROG_OLD;
											for(k=0x00;k<0x400;k++)
												IAPBuffer[k]=PLC_SYS1[k];
											IAPBuffer[0x2F0]=0x00;//即将下载(更新)程序，清除程序已转换标识
											STM32FLASH_Write((u32)PLC_SYS1,(u16*)IAPBuffer,0x200);
										}
										else if(ReceiveBufferLast[0x1C]==0x41)
										{
											PlcCommStatus=0x41;
											IAPAddress=(u32)PLC_DATA;
										}
										else if(ReceiveBufferLast[0x1C]==0x42)
										{
											PlcCommStatus=0x42;
											IAPAddress=(u32)PLC_SYS2;
										}
										Reply_1Bor1C_38or41or42(0x1B,PlcCommStatus,1);
									}
								}
								else//if((PLC_SYS2[k]!=0x01)&&(PassWordFlag==0))//
									SendFill(ReplyD241HFor11H_0FH,0x13);
							}
							break;
						}
						case 0x1D://即将上传程序
						{
							if((ReceiveBufferLast[0x01]==0x1F)&&(ReceiveBufferLast[0x0E]==0x12))
							{
								k=0x9D;
								if((PLC_SYS2[k]==0x01)||(PLC_SYS2[k]==0x02)||(PassWordFlag!=0))//
								{
									if((ReceiveBufferLast[0x1D]==0x30)&&(ReceiveBufferLast[0x1E]==0x30)&&(ReceiveBufferLast[0x1F]==0x30)&&(ReceiveBufferLast[0x20]==0x30))
									{
										ProgramUploadCount=0;//已上传程序长度
										PlcCommStatus=ReceiveBufferLast[0x1C];
										if(PlcCommStatus==0x38)
										{									
											ProgramLength=(PLC_PROG_OLD[0x0A]<<8)+PLC_PROG_OLD[0x0B];
										}
										else if(PlcCommStatus==0x41)
										{
											ProgramLength=(PLC_DATA[0x0A]<<8)+PLC_DATA[0x0B];
										}
										else if(PlcCommStatus==0x42)
										{
											ProgramLength=(PLC_SYS2[0x0A]<<8)+PLC_SYS2[0x0B];
										}
										SendBuffer[0]=SendBuffer[1]=0x1F;
										SendBuffer[2]=0x68;
										SendBuffer[3]=0x00;
										SendBuffer[4]=0x02;////2+8=A+32=3C+3=3F+10=4F+1D=6C+1=6D+1=6E+7=75
										SendBuffer[5]=0x08;
										SendBuffer[6]=0x32;
										SendBuffer[7]=0x03;
										SendBuffer[8]=0x00;
										SendBuffer[9]=0x00;
										SendBuffer[0x0A]=ReceiveBufferLast[0x0B];
										SendBuffer[0x0B]=ReceiveBufferLast[0x0C];
										SendBuffer[0x0C]=0x00;
										SendBuffer[0x0D]=0x10;
										SendBuffer[0x0E]=0x00;
										SendBuffer[0x0F]=0x00;
										SendBuffer[0x10]=0x00;
										SendBuffer[0x11]=0x00;
										SendBuffer[0x12]=0x1D;
										SendBuffer[0x13]=0x00;
										SendBuffer[0x14]=0x01;
										SendBuffer[0x15]=0x00;
										SendBuffer[0x16]=0x00;
										SendBuffer[0x17]=0x00;
										SendBuffer[0x18]=0x00;
										SendBuffer[0x19]=0x01;
										SendBuffer[0x1A]=0x07;
										SendBuffer[0x1B]=0x00;
										SendBuffer[0x1C]=0x00;
										h=ProgramLength/10000;
										SendBuffer[0x1D]=HEX_ASCII[h];
										h=(ProgramLength%10000)/1000;
										SendBuffer[0x1E]=HEX_ASCII[h];
										h=(ProgramLength%1000)/100;
										SendBuffer[0x1F]=HEX_ASCII[h];
										h=(ProgramLength%100)/10;
										SendBuffer[0x20]=HEX_ASCII[h];
										h=ProgramLength%10;
										SendBuffer[0x21]=HEX_ASCII[h];
							////			CheckSum=0x75 + SendBuffer[0x0A]+SendBuffer[0x0B]+SendBuffer[0x1D]+SendBuffer[0x1E]+SendBuffer[0x1F]+SendBuffer[0x20]+SendBuffer[0x21];
							////			SendBuffer[0x22]=CheckSum;
										SendBuffer[0x22]=0x75 + SendBuffer[0x0A]+SendBuffer[0x0B]+SendBuffer[0x1D]+SendBuffer[0x1E]+SendBuffer[0x1F]+SendBuffer[0x20]+SendBuffer[0x21];
										SendBuffer[0x23]=0x16;
										USART1_DR=0x68;
										SendRemain=0x24;
									}
									else//if((ReceiveBufferLast[0x1D]!=0x30)||(ReceiveBufferLast[0x1E]!=0x30)||(ReceiveBufferLast[0x1F]!=0x30)||(ReceiveBufferLast[0x20]!=0x30))
									{
										SendFill(Reply8404HFor11H_0FH,0x13);
									}
								}
								else//if((PLC_SYS2[k]!=0x01)&&(PLC_SYS2[k]!=0x02)&&(PassWordFlag==0))//
								{
									SendFill(ReplyD241HFor11H_0FH,0x13);
								}
							}
							break;
						}
						case 0x1E://正式上传程序
						{
							if((ReceiveBufferLast[0x01]==0x15)&&(ReceiveBufferLast[0x0E]==0x08))
							{
								m=0x18;
								if(ProgramLength>(ProgramUploadCount+0xDE))
								{
									SendBuffer[0x13]=0x01;
									SendBuffer[0x15]=0xDE;
									SendBuffer[0x0F]=0xE2;
									CheckSum=0xC1;
									if(PlcCommStatus==0x38)
									{
										for(k=0;k<0xDE;k++)
										{
											SendBuffer[m]=PLC_PROG_OLD[ProgramUploadCount+k];
											CheckSum=CheckSum + SendBuffer[m];
											m++;
										}
									}
									else if(PlcCommStatus==0x41)
									{
										for(k=0;k<0xDE;k++)
										{
											SendBuffer[m]=PLC_DATA[ProgramUploadCount+k];
											CheckSum=CheckSum + SendBuffer[m];
											m++;
										}
									}
									else if(PlcCommStatus==0x42)
									{
										for(k=0;k<0xDE;k++)
										{
											SendBuffer[m]=PLC_SYS2[ProgramUploadCount+k];
											CheckSum=CheckSum + SendBuffer[m];
											m++;
										}
									}
									ProgramUploadCount=ProgramUploadCount+0xDE;
								}
								else//if(ProgramLength<=(ProgramUploadCount+0xDE))
								{
									SendBuffer[0x13]=0x00;
									SendBuffer[0x15]=ProgramLength-ProgramUploadCount;
									SendBuffer[0x0F]=SendBuffer[0x15]+0x04;
									CheckSum=(SendBuffer[0x15]<<1)+0x04;
									if(PlcCommStatus==0x38)
									{
										for(;ProgramUploadCount<ProgramLength;ProgramUploadCount++)
										{
											SendBuffer[m]=PLC_PROG_OLD[ProgramUploadCount];
											CheckSum=CheckSum + SendBuffer[m];
											m++;
										}
									}
									else if(PlcCommStatus==0x41)
									{
										for(;ProgramUploadCount<ProgramLength;ProgramUploadCount++)
										{
											SendBuffer[m]=PLC_DATA[ProgramUploadCount];
											CheckSum=CheckSum + SendBuffer[m];
											m++;
										}
									}
									else if(PlcCommStatus==0x42)
									{
										for(;ProgramUploadCount<ProgramLength;ProgramUploadCount++)
										{
											SendBuffer[m]=PLC_SYS2[ProgramUploadCount];
											CheckSum=CheckSum + SendBuffer[m];
											m++;
										}
									}
									PlcCommStatus=0;
								}
								
								SendBuffer[0]=SendBuffer[1]=m-0x03;
								SendBuffer[2]=0x68;
								SendBuffer[3]=0x00;
								SendBuffer[4]=0x02;////2+8=A+32=3C+7=43+C=4F+01=50+12=62+8=6A+12=7C+88=4+11=15+FF+9=1D+1=1E+
								SendBuffer[5]=0x08;
								SendBuffer[6]=0x32;
								SendBuffer[7]=0x03;
								SendBuffer[8]=0x00;
								SendBuffer[9]=0x00;
								SendBuffer[0x0A]=ReceiveBufferLast[0x0B];
								SendBuffer[0x0B]=ReceiveBufferLast[0x0C];
								SendBuffer[0x0C]=0x00;
								SendBuffer[0x0D]=0x02;
								SendBuffer[0x0E]=0x00;
								////SendBuffer[0x0F]=0x00;
								SendBuffer[0x10]=0x00;
								SendBuffer[0x11]=0x00;
								SendBuffer[0x12]=0x1E;
								////SendBuffer[0x13]=0x00;
								SendBuffer[0x14]=0x00;
								////SendBuffer[0x15]=0x00;
								SendBuffer[0x16]=0x00;
								SendBuffer[0x17]=0xFB;
								
					////			CheckSum=CheckSum+0x5A +SendBuffer[0x0A]+SendBuffer[0x0B];
					////			SendBuffer[m]=CheckSum;
								SendBuffer[m]=CheckSum+0x5A +SendBuffer[0x0A]+SendBuffer[0x0B];
								SendBuffer[m+1]=0x16;
								USART1_DR=0x68;
								SendRemain=m+2;
							}
							break;
						}
						case 0x1F://上传程序完成
						{
							if((ReceiveBufferLast[0x01]==0x15)&&(ReceiveBufferLast[0x0E]==0x08))
							{
								SendFill(Reply1FHFor13H_10H,0x14);
							}
							break;
						}
						case 0x28:
						{
							if((ReceiveBufferLast[0x01]==0x21)&&(ReceiveBufferLast[0x0E]==0x14))
							{
								PlcStatus=1;
								SendFill(Reply28HFor13H_10H,0x14);
							}
							else if((ReceiveBufferLast[0x01]==0x27)&&(ReceiveBufferLast[0x0E]==0x1A))
							{
								if(PlcCommStatus==0)
								{
									if(ReceiveBufferLast[0x1E]==0x38)//清除程序块
									{
										for(k=0;k<0x70;k++)
										IAPBuffer[k]=PLC_PROG_DATA_SYS2_INIT[k];
										for(;k<0x200;k++)
											IAPBuffer[k]=0x00;
										STM32FLASH_Write((u32)PLC_PROG_OLD,(u16*)IAPBuffer,0x200);
										PLC_Prog_Update();//程序代码转换
										PLC_Jiedian();//接点序号对应步号  跳转标号、子程序入口步号、接点序号
									}
									else if(ReceiveBufferLast[0x1E]==0x41)//清除数据块
									{
										for(k=0;k<0x40;k++)
										IAPBuffer[k]=PLC_PROG_DATA_SYS2_INIT[k+0x70];
										for(;k<0x200;k++)
											IAPBuffer[k]=0x00;
										STM32FLASH_Write((u32)PLC_DATA,(u16*)IAPBuffer,0x200);
									}
								}
								else
									PlcCommStatus=0;
								SendFill(Reply28HFor13H_10H,0x14);
							}
							break;
						}
						case 0x29:
						{
							if((ReceiveBufferLast[0x01]==0x1D)&&(ReceiveBufferLast[0x0E]==0x10))
							{
								PlcStatus=0;
								SendFill(Reply29HFor13H_10H,0x14);
							}
							break;
						}
					}
				}
				else if((ReceiveBufferLast[0x10]==0x06)||(ReceiveBufferLast[0x10]==0x08))
				{
					if(ReceiveBufferLast[0x11]==0x05)//写操作
					{
						if((ReceiveBufferLast[0x01]==0x21)||(ReceiveBufferLast[0x01]==0x23))
						{
							pianyi=(ReceiveBufferLast[0x1C]<<16)+(ReceiveBufferLast[0x1D]<<8)+ReceiveBufferLast[0x1E];
							n=AddressBaseFrom(ReceiveBufferLast[0x1B])+(pianyi>>3);
							if(ReceiveBufferLast[0x22]==1)
								m=1;
							else//if((ReceiveBufferLast[0x22]==0x08)||(ReceiveBufferLast[0x22]==0x10)||(ReceiveBufferLast[0x22]==0x20))
								m=ReceiveBufferLast[0x22]>>3;//m=ReceiveBufferLast[0x22]/8;
							if(ReceiveBufferLast[0x20]==0x04)
							{
								for(h=0;h<m;h++)
								{
									PLC_BYTE(n)=ReceiveBufferLast[0x23+h];
									n++;
								}
							}
							else if(ReceiveBufferLast[0x20]==0x03)
							{
								h=pianyi&0x07;
								if(ReceiveBufferLast[0x23]==0)
									PLC_BYTE(n)=PLC_BYTE(n)&(~(1<<h));
								else//if(ReceiveBufferLast[0x23]==1)
									PLC_BYTE(n)=PLC_BYTE(n)|(1<<h);
							}
							SendFill(ReplyAfterWrite,0x16);
						}
					}
				}
			}
			else if(ReceiveBufferLast[8]==0x03)
			{
				if((ReceiveBufferLast[0x0E]==0x02)&&(ReceiveBufferLast[0x13]==0x1B)&&(ReceiveBufferLast[0x18]==0xFB))
				{
					length1=ReceiveBufferLast[0x16];
					k=0;
					if((length1+IAPCount)>=0x800)
					{
						for(;IAPCount<0x800;IAPCount++,k++)
							IAPBuffer[IAPCount]=ReceiveBufferLast[k+0x19];
						IAPCount=0;
						STM32FLASH_Write(IAPAddress,(u16*)IAPBuffer,0x400);
						IAPAddress=IAPAddress+0x800;					
					}
					for(;k<length1;k++)
					{
						IAPBuffer[IAPCount]=ReceiveBufferLast[k+0x19];
						IAPCount++;
					}
					if(ReceiveBufferLast[0x14]==0x00)
					{
						for(k=IAPCount;k<0x800;k++)
							IAPBuffer[k]=0xFF;
						STM32FLASH_Write(IAPAddress,(u16*)IAPBuffer,0x400);
						if(PlcCommStatus==0x38)//下载的是程序块
						{
							PLC_Prog_Update();//程序代码转换//
							PLC_Jiedian();//接点序号对应步号  跳转标号、子程序入口步号、接点序号
						}
						Reply_1Bor1C_38or41or42(0x1C,PlcCommStatus,0);
					}
					else//if(ReceiveBufferLast[0x14]==0x01)
					{
						Reply_1Bor1C_38or41or42(0x1B,PlcCommStatus,0);
					}
				}
			}
			else if(ReceiveBufferLast[8]==0x07)
			{
				if(ReceiveBufferLast[0x0E]==0x0C)
				{
					switch(ReceiveBufferLast[0x10])
					{
						case 0x04://if(ReceiveBufferLast[0x10]==0x04)//
						{
							if(ReceiveBufferLast[0x17]==0x0D)
							{
								SendFill(FF880D_1DH1FH,0x23);
							}
							else if(ReceiveBufferLast[0x17]==0x17)
							{
								SendFill(FF8817_1DH41H,0x45);
							}
							else if((ReceiveBufferLast[0x15]==0x12)&&(ReceiveBufferLast[0x16]==0x48))
							{
								if(ReceiveBufferLast[0x17]==0x11)
								{
									Monitor();//程序状态监控响应
								}
								else if(ReceiveBufferLast[0x17]==0x13)
								{
								}
							}
							break;
						}
						case 0x06://else if(ReceiveBufferLast[0x10]==0x06)
						{
							if((ReceiveBufferLast[0x15]==0x12)&&(ReceiveBufferLast[0x16]==0x48)&&(ReceiveBufferLast[0x17]==0x0C))
							{
								SendFill(R0C_00_06_00_01_12_08_12_48_0C_1DH,0x21);
							}
							break;
						}
						case 0x08://else if(ReceiveBufferLast[0x10]==0x08)
						{
							if((ReceiveBufferLast[0x15]==0x12)&&(ReceiveBufferLast[0x16]==0x48)&&(ReceiveBufferLast[0x17]==0x10))
							{
								MonitorStart=(ReceiveBufferLast[0x21]<<8)+ReceiveBufferLast[0x22];
								MonitorLength=(ReceiveBufferLast[0x23]<<8)+ReceiveBufferLast[0x24];
								SendFill(R0C_00_08_00_01_12_08_12_48_10_1DH,0x21);
							}
							break;
						}
						case 0x20://else if(ReceiveBufferLast[0x10]==0x20)
						{
							if((ReceiveBufferLast[0x15]==0x12)&&(ReceiveBufferLast[0x16]==0x48)&&(ReceiveBufferLast[0x17]==0x0C))
							{
								SendFill(R0C_00_20_00_01_12_08_12_48_0C_1EH,0x22);
							}
							break;
						}
					}
				}
				else if(ReceiveBufferLast[0x0E]==0x08)
				{
					if(ReceiveBufferLast[0x10]==0x0C)
					{
						if(ReceiveBufferLast[0x15]==0x11)
						{
							if((ReceiveBufferLast[0x16]==0x43)&&(ReceiveBufferLast[0x17]==0x03))
							{
								for(k=0;k<0x26;k++)
								{
									SendBuffer[k]=FF1308_21H47H[k+1];
								}
								SendBuffer[0x0A]=ReceiveBufferLast[0x0B];
								SendBuffer[0x0B]=ReceiveBufferLast[0x0C];
								CheckSum=SendBuffer[0x0A]+SendBuffer[0x0B]+0xAC;
								if(ReceiveBufferLast[0x1E]==0x38)
								{
									for(m=0;m<0x24;m++)
									{
										SendBuffer[k]=PLC_PROG_OLD[m];
										CheckSum=CheckSum+SendBuffer[k];
										k++;
									}
								}
								else if(ReceiveBufferLast[0x1E]==0x41)
								{
									for(m=0;m<0x24;m++)
									{
										SendBuffer[k]=PLC_DATA[m];
										CheckSum=CheckSum+SendBuffer[k];
										k++;
									}
								}
								else if(ReceiveBufferLast[0x1E]==0x42)
								{
									for(m=0;m<0x24;m++)
									{
										SendBuffer[k]=PLC_SYS2[m];
										CheckSum=CheckSum+SendBuffer[k];
										k++;
									}
								}
								SendBuffer[k]=CheckSum;
								k++;
								SendBuffer[k]=0x16;
								k++;
								USART1_DR=0x68;
								SendRemain=k;
							}
							else if((ReceiveBufferLast[0x16]==0x45)&&(ReceiveBufferLast[0x17]==0x01))//验证密码
							{
								SendBuffer[0]=SendBuffer[1]=0x1D;
								SendBuffer[2]=0x68;
								SendBuffer[3]=0x00;
								SendBuffer[4]=0x02;////2+8=A+32=3C+3=3F+10=4F+1D=6C+1=6D+1=6E+7=75
								SendBuffer[5]=0x08;
								SendBuffer[6]=0x32;
								SendBuffer[7]=0x07;
								SendBuffer[8]=0x00;
								SendBuffer[9]=0x00;
								SendBuffer[0x0A]=ReceiveBufferLast[0x0B];
								SendBuffer[0x0B]=ReceiveBufferLast[0x0C];
								SendBuffer[0x0C]=0x00;
								SendBuffer[0x0D]=0x0C;
								SendBuffer[0x0E]=0x00;
								SendBuffer[0x0F]=0x04;
								SendBuffer[0x10]=0x00;
								SendBuffer[0x11]=0x01;
								SendBuffer[0x12]=0x12;
								SendBuffer[0x13]=0x08;
								SendBuffer[0x14]=0x12;
								SendBuffer[0x15]=0x85;
								SendBuffer[0x16]=0x01;
								SendBuffer[0x18]=0x00;
								SendBuffer[0x19]=0x00;
								SendBuffer[0x1C]=0x0A;
								SendBuffer[0x1D]=0x00;
								SendBuffer[0x1E]=0x00;
								SendBuffer[0x1F]=0x00;
								k=0x9E;
								if((ReceiveBufferLast[0x1F]==PLC_SYS2[k+2])&&(ReceiveBufferLast[0x20]==PLC_SYS2[k+3])&&(ReceiveBufferLast[0x23]==PLC_SYS2[k+6])&&(ReceiveBufferLast[0x24]==PLC_SYS2[k+7])
								&&((ReceiveBufferLast[0x1D]+PLC_SYS2[k])==0xFF)&&((ReceiveBufferLast[0x1E]+PLC_SYS2[k+1])==0xFF)
								&&((ReceiveBufferLast[0x21]+PLC_SYS2[k+4])==0xFF)&&((ReceiveBufferLast[0x22]+PLC_SYS2[k+5])==0xFF))
								{
									SendBuffer[0x17]=0x01;
									SendBuffer[0x1A]=0x00;
									SendBuffer[0x1B]=0x00;
									CheckSum=0x11;
									PassWordFlag=1;//密码通过
								}
								else if((ReceiveBufferLast[0x1D]==0x16)&&(ReceiveBufferLast[0x1E]==0x19)&&(ReceiveBufferLast[0x1F]==0x06)&&(ReceiveBufferLast[0x20]==0x0D)
									  &&(ReceiveBufferLast[0x21]==0x01)&&(ReceiveBufferLast[0x22]==0x08)&&(ReceiveBufferLast[0x23]==0x18)&&(ReceiveBufferLast[0x24]==0x1E))
								{//清除系统块
									SendBuffer[0x17]=0x01;
									SendBuffer[0x1A]=0x00;
									SendBuffer[0x1B]=0x00;
									CheckSum=0x11;
									for(k=0;k<0x170;k++)
										IAPBuffer[k]=PLC_PROG_DATA_SYS2_INIT[k+0xB0];
									for(;k<0x200;k++)
										IAPBuffer[k]=0x00;
									STM32FLASH_Write((u32)PLC_SYS2,(u16*)IAPBuffer,0x200);
								}	
								else//密码输入错误
								{
									SendBuffer[0x17]=0x00;
									SendBuffer[0x1A]=0xD6;
									SendBuffer[0x1B]=0x02;
									CheckSum=0xE8;
								}
								
					////			CheckSum+=SendBuffer[0x0A]+SendBuffer[0x0B];
					////			SendBuffer[0x20]=CheckSum;
								SendBuffer[0x20]=CheckSum + SendBuffer[0x0A]+SendBuffer[0x0B];
								SendBuffer[0x21]=0x16;
								USART1_DR=0x68;
								SendRemain=0x22;
							}
						}
					}
					else if(ReceiveBufferLast[0x10]==0x04)
					{
						if((ReceiveBufferLast[0x15]==0x11)&&(ReceiveBufferLast[0x16]==0x43)&&(ReceiveBufferLast[0x17]==0x01))
							SendFill(R08_00_04_00_01_12_04_11_43_01_39H,0x3D);
						else if((ReceiveBufferLast[0x15]==0x11)&&(ReceiveBufferLast[0x16]==0x45)&&(ReceiveBufferLast[0x17]==0x02))
							SendFill(R08_00_04_00_01_12_04_11_45_02_1DH,0x21);
					}
					else if(ReceiveBufferLast[0x10]==0x06)
					{
						if((ReceiveBufferLast[0x15]==0x11)&&(ReceiveBufferLast[0x16]==0x43)&&(ReceiveBufferLast[0x17]==0x02))
							SendFill(R08_00_06_00_01_12_04_11_43_02_21H,0x25);
					}
				}
			}
		}
		else
		{
////		USART1_DR=0xF5;
			SendRemain==0;
		}
	}
	else
	{
///		USART1_DR=0xF3;
		SendRemain==0;
	}
}




void UartProcess(void)
{
	u8 CheckSum;
	u16 k;
	
	if((CommFlag&0x03)==0x02)//if(((BIT_TEST(CommFlag,0))==0)&&((BIT_TEST(CommFlag,1))!=0))//if((SEND_FLAG==0)&&(RECEIVE_FINISH==1))//如果没有正在发送数据  并且  串口接收完
	{
		if(ReceiveBuffer[ReceiveCount-1]==0x16)//接收数据以0x16结尾
		{
			if((ReceiveBuffer[0]==0x10)&&(ReceiveBuffer[1]==0x02)&&(ReceiveBuffer[2]==0x00)&&(ReceiveCount==6))//10 02 00 49 4B 16或10 02 00 5C(7C) 5E(7E) 16
			{
				CheckSum=ReceiveBuffer[1]+ReceiveBuffer[2]+ReceiveBuffer[3];
				if(CheckSum==ReceiveBuffer[4])
				{
					UartProcessOK();
				}
				else
				{
		////		USART1_DR=0xF2;
					SendRemain==0;
				}	
			}
			else if((ReceiveBuffer[0]==0x68)&&(ReceiveBuffer[3]==0x68)&&(ReceiveBuffer[1]==(ReceiveCount-6))&&(ReceiveBuffer[2]==(ReceiveCount-6)))
			{
				CheckSum=0;
				for(k=4;(k+2)<ReceiveCount;k++)
					CheckSum+=ReceiveBuffer[k];
				if(CheckSum==ReceiveBuffer[ReceiveCount-2])
				{
					for(k=0;k<ReceiveCount;k++)
						ReceiveBufferLast[k]=ReceiveBuffer[k];
					ReceiveCountLast=ReceiveCount;
					USART1_DR=0xE5;					
					SendRemain==0;	
					PpiTime=5005;
				}
				else
				{
		////		USART1_DR=0xF4;
					SendRemain==0;
				}
			}
			else
			{
//			//	USART1_DR=0xFA;
				SendRemain==0;
			}
		}
		else
		{
//		//	USART1_DR=0xF0;
			SendRemain==0;
		}
		
		if(SendRemain==0)//SEND_REMAIN==0说明只发送一个字节
			ReceiveCount=0;
		else//if(SEND_COUNT2>0)//SEND_COUNT2>0说明连续发送多个字节 
		{
			BIT_SET(CommFlag,0);//SEND_FLAG=1;
			BIT_CLR(CommFlag,2);//SEND_FINISH=0;
			SendCount=0;
		}
		BIT_CLR(CommFlag,1);//RECEIVE_FINISH=0;
	}
}


