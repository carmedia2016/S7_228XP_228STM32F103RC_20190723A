



#include "about_plc_run.h"

vu16 GET_U16_FROM(vu16 k)
{
	u16 temp = (PLCData.BYTE[k]<<8) + PLCData.BYTE[k+1];
	return temp;
}

vu32 GET_U32_FROM(vu16 k)
{
	u32 temp = (PLCData.BYTE[k]<<24) + (PLCData.BYTE[k+1]<<16) + (PLCData.BYTE[k+2]<<8) + PLCData.BYTE[k+3];
	return temp;
}

void MOV_U16_TO(vu16 dat,vu16 k)
{
	PLCData.BYTE[k] = (dat>>8)&0xFF;
	PLCData.BYTE[k+1] = dat&0xFF;
}

void MOV_U32_TO(vu32 dat,vu16 k)
{
	PLCData.BYTE[k]   = (dat>>24)&0xFF;
	PLCData.BYTE[k+1] = (dat>>16)&0xFF;
	PLCData.BYTE[k+2] = (dat>>8)&0xFF;
	PLCData.BYTE[k+3] = dat&0xFF;
}


//字节传送
void MOV_B(vu16 P)
{
	u32 temp1 = PLC_PROG_NEW[P];
	u32 temp2 = PLC_PROG_NEW[(P+1)];
	u8  temp = temp1>>16;
	if(temp==0)//源操作数为变量
		PLCData.BYTE[temp1&0xFFFF] = PLCData.BYTE[temp2];
	else if(temp==0x40)//源操作数为常数
		PLCData.BYTE[temp1&0xFFFF] = temp2;
}
//字传送
void MOV_W(vu16 P)
{
	u32 temp1 = PLC_PROG_NEW[P];
	u32 temp2 = PLC_PROG_NEW[(P+1)];
	u8  temp = temp1>>16;
	temp1 &= 0xFFFF;
	if(temp==0)//源操作数为变量
		PLC_WORD(temp1) = PLC_WORD(temp2);//	MOV_U16_TO(GET_U16_FROM(temp2),temp1&0xFFFF);
	else if(temp==0x40)//源操作数为常数
		PLC_WORD(temp1) = temp2;//MOV_U16_TO(temp2,temp1&0xFFFF);	
}
//双字传送
void MOV_DW(vu16 P)
{
	u32 temp1 = PLC_PROG_NEW[P];
	u32 temp2 = PLC_PROG_NEW[(P+1)];
	u8  temp = temp1>>16;
	temp1 &= 0xFFFF;
	if(temp==0)//源操作数为变量
		PLC_DWORD(temp1) = PLC_DWORD(temp2);//	MOV_U32_TO(GET_U32_FROM(temp2),temp1&0xFFFF);
	else if(temp==0x40)//源操作数为常数
		PLC_DWORD(temp1) = temp2;//	MOV_U32_TO(temp2,temp1&0xFFFF);			
}



//接通延时定时器
void  TON(vu16 P,vu32 enable)
{
	u32 temp1=PLC_PROG_NEW[P];
	u32 temp2=PLC_PROG_NEW[(P+1)];
	u16 temp3=temp2>>16;
	u32 tim_in_bit=TIM_IN_BIT+temp3;
	u32 tim_bit=TIM_BIT+temp3;;
	temp1=temp1&0xFF;
	if(temp1==0x44)
		temp2=temp2&0xFFFF;
	else if(temp1==0x40)
		temp2=GET_U16_FROM(temp2&0xFFFF);		
	if(enable)//接点接通
	{
		if(PLC_BIT_TEST(tim_in_bit)==0)
			PLCData.W.TCAP[temp3]=PlcMSec;
		else
		{
			temp1=PlcMSec;
			if(temp1<PLCData.W.TCAP[temp3])
				temp1+=30000;
			temp1-=PLCData.W.TCAP[temp3];
			if(temp1>=10)//扫描累计10毫秒以上
			{
				if(((temp3>=33)&&(temp3<=36))||((temp3>=97)&&(temp3<=100)))//10毫秒时基定时器 T33~T36/T97~T100
				{
					temp1/=10;
					PLCData.W.TD[temp3] += temp1;
					PLCData.W.TCAP[temp3] += temp1*10;
					if(PLCData.W.TCAP[temp3] >= 30000)
						PLCData.W.TCAP[temp3] -= 30000;
					if(PLCData.W.TD[temp3]>32767)
						PLCData.W.TD[temp3]=32767;
				}
				else if(temp1>=100)//扫描累计100毫秒以上
				{
					if(((temp3>=37)&&(temp3<=63))||(temp3>100))//100毫秒时基定时器 T37~T63/T101~T255
					{
						temp1/=100;
						PLCData.W.TD[temp3] += temp1;
						PLCData.W.TCAP[temp3] += temp1*100;
						if(PLCData.W.TCAP[temp3] >= 30000)
							PLCData.W.TCAP[temp3] -= 30000;
						if(PLCData.W.TD[temp3]>32767)
							PLCData.W.TD[temp3]=32767;
					}
				}
			}
			if(PLCData.W.TD[temp3]>=temp2)
				PLC_BIT_ON(tim_bit);//定时器触点动作
			else//if(PLCData.W.TD[temp3] < temp2)
				PLC_BIT_OFF(tim_bit);//定时器触点不动作
		}
		PLC_BIT_ON(tim_in_bit);//线圈输入ON记忆
	}
	else//if(enable==0)//接点断开
	{
		PLCData.W.TD[temp3]=0;//定时器当前值清零
		PLC_BIT_OFF(tim_bit);//定时器触点不动作
		PLC_BIT_OFF(tim_in_bit);//线圈输入OFF记忆
	}
}

//有记忆接通延时定时器
void  TONR(vu16 P,vu32 enable)
{
	u32 temp1=PLC_PROG_NEW[P];
	u32 temp2=PLC_PROG_NEW[(P+1)];
	u16 temp3=temp2>>16;
	u32 tim_in_bit=TIM_IN_BIT+temp3;
	u32 tim_bit=TIM_BIT+temp3;;
	temp1=temp1&0xFF;
	if(temp1==0x44)
		temp2=temp2&0xFFFF;
	else if(temp1==0x40)
		temp2=GET_U16_FROM(temp2&0xFFFF);		
	if(enable)//接点接通
	{
		if(PLC_BIT_TEST(tim_in_bit)==0)
			PLCData.W.TCAP[temp3]=PlcMSec;
		else
		{
			temp1=PlcMSec;
			if(temp1<PLCData.W.TCAP[temp3])
				temp1+=30000;
			temp1-=PLCData.W.TCAP[temp3];
			if(temp1>=10)//扫描累计10毫秒以上
			{
				if(((temp3>=1)&&(temp3<=4))||((temp3>=65)&&(temp3<=68)))//10毫秒时基有记忆定时器 T1~T4/T65~T68
				{
					temp1/=10;
					PLCData.W.TD[temp3] += temp1;
					PLCData.W.TCAP[temp3] += temp1*10;
					if(PLCData.W.TCAP[temp3] >= 30000)
						PLCData.W.TCAP[temp3] -= 30000;
					if(PLCData.W.TD[temp3]>32767)
						PLCData.W.TD[temp3]=32767;
				}
				else if(temp1>=100)//扫描累计100毫秒以上
				{
					if(((temp3>=5)&&(temp3<=31))||((temp3>=69)&&(temp3<=95)))//100毫秒时基有记忆定时器 T5~T31/T69~T95
					{
						temp1/=100;
						PLCData.W.TD[temp3] += temp1;
						PLCData.W.TCAP[temp3] += temp1*100;
						if(PLCData.W.TCAP[temp3] >= 30000)
							PLCData.W.TCAP[temp3] -= 30000;
						if(PLCData.W.TD[temp3]>32767)
							PLCData.W.TD[temp3]=32767;
					}
				}
			}
			if(PLCData.W.TD[temp3]>=temp2)
				PLC_BIT_ON(tim_bit);//定时器触点动作
			else//if(PLCData.W.TD[temp3] < temp2)
				PLC_BIT_OFF(tim_bit);//定时器触点不动作
		}
		PLC_BIT_ON(tim_in_bit);//线圈输入ON记忆
	}
	else//if(enable==0)//接点断开
		PLC_BIT_OFF(tim_in_bit);//线圈输入OFF记忆
}

//关断延时定时器
void  TOF(vu16 P,vu32 enable)
{
	u32 temp1=PLC_PROG_NEW[P];
	u32 temp2=PLC_PROG_NEW[(P+1)];
	u16 temp3=temp2>>16;
	u32 tim_in_bit=TIM_IN_BIT+temp3;
	u32 tim_bit=TIM_BIT+temp3;;
	temp1=temp1&0xFF;
	if(temp1==0x44)
		temp2=temp2&0xFFFF;
	else if(temp1==0x40)
		temp2=GET_U16_FROM(temp2&0xFFFF);		
	if(enable==0)//接点断开
	{
		if(PLC_BIT_TEST(tim_in_bit))//上次接点接通
			PLCData.W.TCAP[temp3]=PlcMSec;
		else
		{
			temp1=PlcMSec;
			if(temp1<PLCData.W.TCAP[temp3])
				temp1+=30000;
			temp1-=PLCData.W.TCAP[temp3];
			if(temp1>=10)//扫描累计10毫秒以上
			{
				if(((temp3>=33)&&(temp3<=36))||((temp3>=97)&&(temp3<=100)))//10毫秒时基定时器 T33~T36/T97~T100
				{
					temp1/=10;
					PLCData.W.TD[temp3] += temp1;
					PLCData.W.TCAP[temp3] += temp1*10;
					if(PLCData.W.TCAP[temp3] >= 30000)
						PLCData.W.TCAP[temp3] -= 30000;
					if(PLCData.W.TD[temp3]>32767)
						PLCData.W.TD[temp3]=32767;
				}
				else if(temp1>=100)//扫描累计100毫秒以上
				{
					if(((temp3>=37)&&(temp3<=63))||(temp3>100))//100毫秒时基定时器 T37~T63/T101~T255
					{
						temp1/=100;
						PLCData.W.TD[temp3] += temp1;
						PLCData.W.TCAP[temp3] += temp1*100;
						if(PLCData.W.TCAP[temp3] >= 30000)
							PLCData.W.TCAP[temp3] -= 30000;
						if(PLCData.W.TD[temp3]>32767)
							PLCData.W.TD[temp3]=32767;
					}
				}
			}
			if(PLCData.W.TD[temp3]>=temp2)
				PLC_BIT_OFF(tim_bit);//定时器触点不动作
			else//if(PLCData.W.TD[temp3] < temp2)
				PLC_BIT_ON(tim_bit);//定时器触点动作
		}
		PLC_BIT_ON(tim_in_bit);//线圈输入ON记忆
	}
	else//if(enable!=0)//接点接通
	{
		PLCData.W.TD[temp3]=0;//定时器当前值清零
		PLC_BIT_ON(tim_bit);//定时器触点动作
		PLC_BIT_ON(tim_in_bit);//线圈输入ON记忆
	}	
}


/*增计数器指令*/
void  CTU(vu16 P,vu32 enable)//U~UP
{
	u32 temp1=PLC_PROG_NEW[P];
	u32 temp2=PLC_PROG_NEW[(P+1)];
	u16 temp3=temp2>>16;
	u32 ctu_in_bit=CTU_IN_BIT+temp3;
	u32 cnt_bit=CNT_BIT+temp3;;
	temp1=temp1&0xFF;
	if(temp1==0x44)
		temp2=temp2&0xFFFF;
	else if(temp1==0x40)
		temp2=GET_U16_FROM(temp2&0xFFFF);
	
	if(enable&0x01)//复位接点接通
		PLCData.W.CD[temp3]=0;
	else if((enable>>1)&0x01)	
		if(PLC_BIT_TEST(ctu_in_bit)==0)
			if(PLCData.W.CD[temp3]<0x7FFF)
				PLCData.W.CD[temp3]++;	
	
	if(PLCData.W.CD[temp3]>=temp2)
		PLC_BIT_ON(cnt_bit);
	else// if(PLCData.W.CD[temp3]<temp2)
		PLC_BIT_OFF(cnt_bit);
	
	if((enable>>1)&0x01)	
		PLC_BIT_ON(ctu_in_bit);
	else// if(((enable>>1)&0x01)==0)
		PLC_BIT_OFF(ctu_in_bit);
}

/*减计数器指令*/
void  CTD(vu16 P,vu32 enable)//D~DOWN
{
	u32 temp1=PLC_PROG_NEW[P];
	u32 temp2=PLC_PROG_NEW[(P+1)];
	u16 temp3=temp2>>16;
	u32 ct_en_bit=CT_EN_BIT+temp3;
	u32 ctd_in_bit=CTD_IN_BIT+temp3;
	u32 cnt_bit=CNT_BIT+temp3;;
	temp1=temp1&0xFF;
	if(temp1==0x44)
		temp2=temp2&0xFFFF;
	else if(temp1==0x40)
		temp2=GET_U16_FROM(temp2&0xFFFF);
	
	if(enable&0x01)//复位接点接通
		PLCData.W.CD[temp3]=temp2;
	else if((enable>>1)&0x01)	
		if(PLC_BIT_TEST(ctd_in_bit)==0)
			if(PLCData.W.CD[temp3]>0)
				PLCData.W.CD[temp3]--;	
			
	if(PLC_BIT_TEST(ct_en_bit))
	{
		if(PLCData.W.CD[temp3]==0)
			PLC_BIT_ON(cnt_bit);
		else// if(PLCData.W.CD[temp3]>0)
			PLC_BIT_OFF(cnt_bit);
	}
	
	if((enable>>1)&0x01)//计数输入接点接通
	{
		PLC_BIT_ON(ctd_in_bit);
		PLC_BIT_ON(ct_en_bit);
	}
	else// if(((enable>>1)&0x01)==0)
		PLC_BIT_OFF(ctd_in_bit);	
}

/*增减计数器指令*/
void  CTUD(vu16 P,vu32 enable)
{
	u32 temp1=PLC_PROG_NEW[P];
	u32 temp2=PLC_PROG_NEW[(P+1)];
	u16 temp3=temp2>>16;
	u32 ctu_in_bit=CTU_IN_BIT+temp3;
	u32 ctd_in_bit=CTD_IN_BIT+temp3;
	u32 cnt_bit=CNT_BIT+temp3;;
	temp1=temp1&0xFF;
	if(temp1==0x44)
		temp2=temp2&0xFFFF;
	else if(temp1==0x40)
		temp2=GET_U16_FROM(temp2&0xFFFF);
	
	if(enable&0x01)//复位接点接通
		PLCData.W.CD[temp3]=0;
	else
	{
		if((enable>>1)&0x01)	
			if(PLC_BIT_TEST(ctd_in_bit)==0)
				PLCData.W.CD[temp3]--;
		if((enable>>2)&0x01)	
			if(PLC_BIT_TEST(ctu_in_bit)==0)
				PLCData.W.CD[temp3]++;
	}
	
	if(PLCData.W.CD[temp3]>=temp2)
		PLC_BIT_ON(cnt_bit);
	else// if(PLCData.W.CD[temp3]<temp2)
		PLC_BIT_OFF(cnt_bit);
	
	if((enable>>1)&0x01)	
		PLC_BIT_ON(ctd_in_bit);
	else// if(((enable>>1)&0x01)==0)
		PLC_BIT_OFF(ctd_in_bit);
	
	if((enable>>2)&0x01)	
		PLC_BIT_ON(ctu_in_bit);
	else// if(((enable>>2)&0x01)==0)
		PLC_BIT_OFF(ctu_in_bit);	
}




//字节取反//F4//
void INV_B(u32 k)
{
	k&=0xFFFF;
	PLCData.BYTE[k]=~PLCData.BYTE[k];
}

//字取反//BE//
void INV_W(u32 k)
{
	k&=0xFFFF;
	PLC_WORD(k)=~PLC_WORD(k);
}
//双字取反//BF//
void INV_DW(u32 k)
{
	k&=0xFFFF;
	PLC_DWORD(k)=~PLC_DWORD(k);	
}



/*
//字节加一//F5//
void INC_B(u32 k)
{
	PLCData.BYTE[k&0xFFFF]++;
}
*/
//字加一//B1//
void INC_W(u32 k)
{
	u16 temp=GET_U16_FROM(k);
	temp++;
	MOV_U16_TO(temp,k);
}
//双字加一//B2//
void INC_DW(u32 k)
{
	u32 temp=GET_U32_FROM(k);
	temp++;
	MOV_U32_TO(temp,k);	
}


/*
//字节减一//F6//
void DEC_B(u32 k)
{
	PLCData.BYTE[k&0xFFFF]--;
}
*/
//字减一//B3//
void DEC_W(u32 k)
{
	u16 temp=GET_U16_FROM(k);
	temp--;
	MOV_U16_TO(temp,k);
}
//双字减一//B4//
void DEC_DW(u32 k)
{
	u32 temp=GET_U32_FROM(k);
	temp--;
	MOV_U32_TO(temp,k);	
}





void  SET_BIT(vu16 P)//位置1/ON  	//FE1F
{
	u32 temp1 = PLC_PROG_NEW[P];//
	u32 temp2 = PLC_PROG_NEW[(P+1)];
	u32 temp3;
	u16 temp4 = 0;
	temp3 = temp2>>24;
	if(temp3==0)
		temp4 = PLCData.BYTE[temp1&0xFFFF];
	else if(temp3==0x40)
		temp4 = temp1&0xFF;
	temp3=temp2&0xFFFFF;
	if(temp4>0)
	{
		if(temp4<0x10)
		{
			while(temp4>0)
			{
				PLC_BIT_ON(temp3);
				temp3++;
				temp4--;
			}
		}
		else//if(temp4>=0x10)
		{
			while(temp3&0x07)
			{
				PLC_BIT_ON(temp3);
				temp3++;
				temp4--;
			}
			while(temp4>=32)
			{
				PLC_DWORD((temp3>>3))=0xFFFFFFFF;
				temp3+=32;
				temp4-=32;
			}
			while(temp4>=16)
			{
				PLC_WORD((temp3>>3))=0xFFFF;
				temp3+=16;
				temp4-=16;
			}
			while(temp4>=8)
			{
				PLCData.BYTE[temp3>>3]=0xFF;
				temp3+=8;
				temp4-=8;
			}
			while(temp4>0)
			{
				PLC_BIT_ON(temp3);
				temp3++;
				temp4--;
			}
		}
	}
}


void  RST_BIT(vu16 P)//位置0/OFF   //FE21
{
	u32 temp1 = PLC_PROG_NEW[P];//  FE21 DDDD    QQXPPPPP
	u32 temp2 = PLC_PROG_NEW[(P+1)];
	u32 temp3;
	u16 temp4 = 0;
	temp3 = temp2>>24;
	if(temp3==0)
		temp4 = PLCData.BYTE[temp1&0xFFFF];
	else if(temp3==0x40)
		temp4 = temp1&0xFF;
	temp3=temp2&0xFFFFF;
	if(temp4>0)
	{
		if((temp3>=0x400)&&(temp3<0x600))//定时器T/计数器C
		{
			while(temp4>0)
			{
				PLC_BIT_OFF(temp3);
				PLCData.W.TD[temp3-0x400]=0;
				temp3++;
				temp4--;
			}
		}
		else
		{
			if(temp4<0x10)
			{
				while(temp4>0)
				{
					PLC_BIT_OFF(temp3);
					temp3++;
					temp4--;
				}
			}
			else//if(temp4>=0x10)
			{
				while(temp3&0x07)
				{
					PLC_BIT_OFF(temp3);
					temp3++;
					temp4--;
				}
				while(temp4>=32)
				{
					PLC_DWORD((temp3>>3))=0;
					temp3+=32;
					temp4-=32;
				}
				while(temp4>=16)
				{
					PLC_WORD((temp3>>3))=0;
					temp3+=16;
					temp4-=16;
				}
				while(temp4>=8)
				{
					PLCData.BYTE[temp3>>3]=0;
					temp3+=8;
					temp4-=8;
				}
				while(temp4>0)
				{
					PLC_BIT_OFF(temp3);
					temp3++;
					temp4--;
				}
			}
		}
	}
}




//字节循环左移
void  ROL_B(vu16 P)
{
	u32 temp1 = PLC_PROG_NEW[P];//
	u32 temp2 = PLC_PROG_NEW[(P+1)];
	u8  temp3 = PLCData.BYTE[temp2>>16];
	u8  temp4 = 0;
	temp1 = temp1&0xFF;
	if(temp1==0)
		temp4 = (PLCData.BYTE[temp2&0xFFFF])&0x07;
	else if(temp1==0x40)
		temp4 = temp2&0x07;
	PLCData.BYTE[temp2>>16] = (temp3<<temp4) | (temp3>>(8-temp4));
}

//字循环左移
void  ROL_W(vu16 P)
{
	u32 temp1 = PLC_PROG_NEW[P];//
	u32 temp2 = PLC_PROG_NEW[(P+1)];
	u16 temp3 = GET_U16_FROM(temp2>>16);
	u8  temp4 = 0;
	temp1 = temp1&0xFF;
	if(temp1==0)
		temp4 = (PLCData.BYTE[temp2&0xFFFF])&0x0F;
	else if(temp1==0x40)
		temp4 = temp2&0x0F;
	temp3 = (temp3<<temp4) | (temp3>>(16-temp4));	
	MOV_U16_TO(temp3,(temp2>>16));
}

//双字循环左移
void  ROL_DW(vu16 P)
{
	u32 temp1 = PLC_PROG_NEW[P];//
	u32 temp2 = PLC_PROG_NEW[(P+1)];
	u32 temp3 = GET_U32_FROM(temp2>>16);
	u8  temp4 = 0;
	temp1 = temp1&0xFF;
	if(temp1==0)
		temp4 = (PLCData.BYTE[temp2&0xFFFF])&0x01F;
	else if(temp1==0x40)
		temp4 = temp2&0x01F;
	temp3 = (temp3<<temp4) | (temp3>>(32-temp4));	
	MOV_U32_TO(temp3,(temp2>>16));	
}

//字节循环右移
void  ROR_B(vu16 P)
{
	u32 temp1 = PLC_PROG_NEW[P];//
	u32 temp2 = PLC_PROG_NEW[(P+1)];
	u8  temp3 = PLCData.BYTE[temp2>>16];
	u8  temp4 = 0;
	temp1 = temp1&0xFF;
	if(temp1==0)
		temp4 = (PLCData.BYTE[temp2&0xFFFF])&0x07;
	else if(temp1==0x40)
		temp4 = temp2&0x07;
	PLCData.BYTE[temp2>>16] = (temp3>>temp4) | (temp3<<(8-temp4));	
}

//字循环右移
void  ROR_W(vu16 P)
{
	u32 temp1 = PLC_PROG_NEW[P];//
	u32 temp2 = PLC_PROG_NEW[(P+1)];
	u16 temp3 = GET_U16_FROM(temp2>>16);
	u8  temp4 = 0;
	temp1 = temp1&0xFF;
	if(temp1==0)
		temp4 = (PLCData.BYTE[temp2&0xFFFF])&0x0F;
	else if(temp1==0x40)
		temp4 = temp2&0x0F;
	temp3 = (temp3>>temp4) | (temp3<<(16-temp4));	
	MOV_U16_TO(temp3,(temp2>>16));	
}

//双字节循环右移
void  ROR_DW(vu16 P)
{
	u32 temp1 = PLC_PROG_NEW[P];//
	u32 temp2 = PLC_PROG_NEW[(P+1)];
	u32 temp3 = GET_U32_FROM(temp2>>16);
	u8  temp4 = 0;
	temp1 = temp1&0xFF;
	if(temp1==0)
		temp4 = (PLCData.BYTE[temp2&0xFFFF])&0x01F;
	else if(temp1==0x40)
		temp4 = temp2&0x01F;
	temp3 = (temp3>>temp4) | (temp3<<(32-temp4));	
	MOV_U32_TO(temp3,(temp2>>16));	
}


//字节左移
void  SHL_B(vu16 P)
{
	u32 temp1 = PLC_PROG_NEW[P];//
	u32 temp2 = PLC_PROG_NEW[(P+1)];
	temp1 = temp1&0xFF;
	if(temp1==0)
		PLCData.BYTE[temp2>>16] <<= PLCData.BYTE[temp2&0xFFFF];
	else if(temp1==0x40)
		PLCData.BYTE[temp2>>16] <<= temp2&0xFF;
}

//字左移
void  SHL_W(vu16 P)
{
	u32 temp1 = PLC_PROG_NEW[P];//
	u32 temp2 = PLC_PROG_NEW[(P+1)];
	u16 temp3 = GET_U16_FROM(temp2>>16);
	temp1 = temp1&0xFF;
	if(temp1==0)
		temp3 <<= PLCData.BYTE[temp2&0xFFFF];
	else if(temp1==0x40)
		temp3 <<= temp2&0xFF;
	MOV_U16_TO(temp3,(temp2>>16));
}

//双字左移
void  SHL_DW(vu16 P)
{
	u32 temp1 = PLC_PROG_NEW[P];//
	u32 temp2 = PLC_PROG_NEW[(P+1)];
	u32 temp3 = GET_U32_FROM(temp2>>16);
	temp1 = temp1&0xFF;
	if(temp1==0)
		temp3 <<= PLCData.BYTE[temp2&0xFFFF];
	else if(temp1==0x40)
		temp3 <<= temp2&0xFF;
	MOV_U32_TO(temp3,(temp2>>16));	
}

//字节右移
void  SHR_B(vu16 P)
{
	u32 temp1 = PLC_PROG_NEW[P];//
	u32 temp2 = PLC_PROG_NEW[(P+1)];
	temp1 = temp1&0xFF;
	if(temp1==0)
		PLCData.BYTE[temp2>>16] >>= PLCData.BYTE[temp2&0xFFFF];
	else if(temp1==0x40)
		PLCData.BYTE[temp2>>16] >>= temp2&0xFF;	
}
//字右移
void  SHR_W(vu16 P)
{
	u32 temp1 = PLC_PROG_NEW[P];//
	u32 temp2 = PLC_PROG_NEW[(P+1)];
	u16 temp3 = GET_U16_FROM(temp2>>16);
	temp1 = temp1&0xFF;
	if(temp1==0)
		temp3 >>= PLCData.BYTE[temp2&0xFFFF];
	else if(temp1==0x40)
		temp3 >>= temp2&0xFF;
	MOV_U16_TO(temp3,(temp2>>16));	
}
//双字右移
void  SHR_DW(vu16 P)
{
	u32 temp1 = PLC_PROG_NEW[P];//
	u32 temp2 = PLC_PROG_NEW[(P+1)];
	u32 temp3 = GET_U32_FROM(temp2>>16);
	temp1 = temp1&0xFF;
	if(temp1==0)
		temp3 >>= PLCData.BYTE[temp2&0xFFFF];
	else if(temp1==0x40)
		temp3 >>= temp2&0xFF;
	MOV_U32_TO(temp3,(temp2>>16));	
}




void  ADD_I(vu16 P)//16位整数加法		//AA
{
	u32 temp1 = PLC_PROG_NEW[P];
	u32 temp2 = PLC_PROG_NEW[(P+1)];
	u16 temp3 = GET_U16_FROM(temp1&0xFFFF);
	u8  temp = temp1>>16;
	if(temp==0)
		temp3 += GET_U16_FROM(temp2);//
	else if(temp==0x40)
		temp3 += temp2;
	MOV_U16_TO(temp3,temp1&0xFFFF);			
}
void  ADD_DI(vu16 P)//32位整数加法		//AB
{
	u32 temp1 = PLC_PROG_NEW[P];
	u32 temp2 = PLC_PROG_NEW[(P+1)];
	u32 temp3 = GET_U32_FROM(temp1&0xFFFF);
	u8  temp = temp1>>16;
	if(temp==0)
		temp3 += GET_U32_FROM(temp2);//
	else if(temp==0x40)
		temp3 += temp2;
	MOV_U32_TO(temp3,temp1&0xFFFF);			
}
void  SUB_I(vu16 P)//16位整数减法		//AC
{
	u32 temp1 = PLC_PROG_NEW[P];
	u32 temp2 = PLC_PROG_NEW[(P+1)];
	u16 temp3 = GET_U16_FROM(temp1&0xFFFF);
	u8  temp = temp1>>16;
	if(temp==0)
		temp3 -= GET_U16_FROM(temp2);//
	else if(temp==0x40)
		temp3 -= temp2;
	MOV_U16_TO(temp3,temp1&0xFFFF);			
}
void  SUB_DI(vu16 P)//32位整数减法		//AD
{
	u32 temp1 = PLC_PROG_NEW[P];
	u32 temp2 = PLC_PROG_NEW[(P+1)];
	u32 temp3 = GET_U32_FROM(temp1&0xFFFF);
	u8  temp = temp1>>16;
	if(temp==0)
		temp3 -= GET_U32_FROM(temp2);//
	else if(temp==0x40)
		temp3 -= temp2;
	MOV_U32_TO(temp3,temp1&0xFFFF);		
}
void  MUL_I(vu16 P)//16位整数乘法      //FE12
{
	u8 temp = PLC_PROG_NEW[P];
	u32 temp1 = PLC_PROG_NEW[(P+1)];
	u16 temp2 = GET_U16_FROM(temp1&0xFFFF);
	if(temp==0)
		temp2 *= GET_U16_FROM(temp1>>16);//
	else if(temp==0x40)
		temp2 *= (temp1>>16);
	MOV_U16_TO(temp2,temp1&0xFFFF);	
}
void  MUL_DI(vu16 P)//32位整数乘法		//FE11
{
	u8 temp = PLC_PROG_NEW[P];
	u32 temp1 = PLC_PROG_NEW[(P+1)];
	u32 temp2 = PLC_PROG_NEW[(P+2)];
	u32 temp3 = GET_U32_FROM(temp2);
	if(temp==0)
		temp3 *= GET_U32_FROM(temp1);//
	else if(temp==0x40)
		temp3 *= temp1;
	MOV_U32_TO(temp3,temp2);		
}
void  DIV_I(vu16 P)//16位整数除法		//FE14
{
	u8 temp = PLC_PROG_NEW[P];
	u32 temp1 = PLC_PROG_NEW[(P+1)];
	u16 temp2 = GET_U16_FROM(temp1&0xFFFF);
	if(temp==0)
		temp2 /= GET_U16_FROM(temp1>>16);//
	else if(temp==0x40)
		temp2 /= (temp1>>16);
	MOV_U16_TO(temp2,temp1&0xFFFF);		
}
void  DIV_DI(vu16 P)//32位整数除法		//FE13
{
	u8 temp = PLC_PROG_NEW[P];
	u32 temp1 = PLC_PROG_NEW[(P+1)];
	u32 temp2 = PLC_PROG_NEW[(P+2)];
	u32 temp3 = GET_U32_FROM(temp2);
	if(temp==0)
		temp3 /= GET_U32_FROM(temp1);//
	else if(temp==0x40)
		temp3 /= temp1;
	MOV_U32_TO(temp3,temp2);		
}


void  ADD_R(vu16 P)//浮点数加法		//FE32
{
	
}
void  SUB_R(vu16 P)//浮点数减法		//FE33
{
	
}
void  MUL_R(vu16 P)//浮点数乘法		//FE34
{
	
}
void  DIV_R(vu16 P)//浮点数除法		//FE35
{
	
}


void  SWAP_W(u32 temp)//高低字节交换	//EF
{
	u16 temp1;
	u16 temp2;
	temp &= 0xFFFF;
	temp1 = PLC_WORD(temp);
	temp2 = (temp1<<8) + (temp1>>8);
	PLC_WORD(temp) = temp2;
}

void  AND_B(vu16 P)//字节与		//F1
{
	u32 temp1 = PLC_PROG_NEW[P];
	u32 temp2 = PLC_PROG_NEW[(P+1)];
	u8  temp = temp1>>16;
	if(temp==0)
		PLCData.BYTE[temp1&0xFFFF] &= PLCData.BYTE[temp2];
	else if(temp==0x40)
		PLCData.BYTE[temp1&0xFFFF] &= temp2;
}
void  AND_W(vu16 P)//字与			//B8
{
	u32 temp1 = PLC_PROG_NEW[P];
	u16 temp2 = PLC_PROG_NEW[(P+1)];
	u8  temp = temp1>>16;
	temp1 &= 0xFFFF;
	if(temp==0)
		PLC_WORD(temp1) &= PLC_WORD(temp2);//
	else if(temp==0x40)
		PLC_WORD(temp1) &= temp2;
}
void  AND_DW(vu16 P)//双字与		//B9
{
	u32 temp1 = PLC_PROG_NEW[P];
	u32 temp2 = PLC_PROG_NEW[(P+1)];
	u8  temp = temp1>>16;
	temp1 &= 0xFFFF;
	if(temp==0)
		PLC_DWORD(temp1) &= PLC_DWORD(temp2);//
	else if(temp==0x40)
		PLC_DWORD(temp1) &= temp2;	
}
void  OR_B(vu16 P)//字节或			//F2
{
	u32 temp1 = PLC_PROG_NEW[P];
	u32 temp2 = PLC_PROG_NEW[(P+1)];
	u8  temp = temp1>>16;
	if(temp==0)
		PLCData.BYTE[temp1&0xFFFF] |= PLCData.BYTE[temp2];
	else if(temp==0x40)
		PLCData.BYTE[temp1&0xFFFF] |= temp2;	
}
void  OR_W(vu16 P)//字或			//BA
{
	u32 temp1 = PLC_PROG_NEW[P];
	u16 temp2 = PLC_PROG_NEW[(P+1)];
	u8  temp = temp1>>16;
	temp1 &= 0xFFFF;
	if(temp==0)
		PLC_WORD(temp1) |= PLC_WORD(temp2);//
	else if(temp==0x40)
		PLC_WORD(temp1) |= temp2;	
}
void  OR_DW(vu16 P)//双字或			//BB
{
	u32 temp1 = PLC_PROG_NEW[P];
	u32 temp2 = PLC_PROG_NEW[(P+1)];
	u8  temp = temp1>>16;
	temp1 &= 0xFFFF;
	if(temp==0)
		PLC_DWORD(temp1) |= PLC_DWORD(temp2);//
	else if(temp==0x40)
		PLC_DWORD(temp1) |= temp2;			
}
void  XOR_B(vu16 P)//字节异或		//F3
{
	u32 temp1 = PLC_PROG_NEW[P];
	u32 temp2 = PLC_PROG_NEW[(P+1)];
	u8  temp = temp1>>16;
	if(temp==0)
		PLCData.BYTE[temp1&0xFFFF] ^= PLCData.BYTE[temp2];
	else if(temp==0x40)
		PLCData.BYTE[temp1&0xFFFF] ^= temp2;	
}
void  XOR_W(vu16 P)//字异或			//BC
{
	u32 temp1 = PLC_PROG_NEW[P];
	u16 temp2 = PLC_PROG_NEW[(P+1)];
	u8  temp = temp1>>16;
	temp1 &= 0xFFFF;
	if(temp==0)
		PLC_WORD(temp1) ^= PLC_WORD(temp2);//
	else if(temp==0x40)
		PLC_WORD(temp1) ^= temp2;	
}
void  XOR_DW(vu16 P)//双字异或		//BD
{
	u32 temp1 = PLC_PROG_NEW[P];
	u32 temp2 = PLC_PROG_NEW[(P+1)];
	u32 temp3 = GET_U32_FROM(temp1&0xFFFF);
	u8  temp = temp1>>16;
	temp1 &= 0xFFFF;
	if(temp==0)
		PLC_DWORD(temp1) ^= PLC_DWORD(temp2);//
	else if(temp==0x40)
		PLC_DWORD(temp1) ^= temp2;
}






vu32  LD_W_E(vu16 P,vu32 enable)		//LDW=//0x90
{
	u8 temp1 = PLC_PROG_NEW[P];
	u32 temp2 = PLC_PROG_NEW[(P+1)];
	u16 temp3 = 0;
	u16 temp4 = 0;
	if((temp1>>4)==0x04)
		temp3 = temp2>>16;
	else if((temp1>>4)==0x00)
		temp3 = GET_U16_FROM(temp2>>16);
	if((temp1&0x0F)==0x04)
		temp4 = temp2&0xFFFF;
	else if((temp1&0x0F)==0x00)
		temp4 = GET_U16_FROM(temp2&0xFFFF);
	enable<<=1;
	if(temp3==temp4)
		enable|=0x01;
	return  enable;
}
vu32  LD_B_E(vu16 P,vu32 enable)		//LDB=//0x91
{
	u8 temp1 = PLC_PROG_NEW[P];
	u32 temp2 = PLC_PROG_NEW[(P+1)];
	u8 temp3 = 0;
	u8 temp4 = 0;
	if((temp1>>4)==0x04)
		temp3 = temp2>>16;
	else if((temp1>>4)==0x00)
		temp3 = PLCData.BYTE[temp2>>16];
	if((temp1&0x0F)==0x04)
		temp4 = temp2&0xFFFF;
	else if((temp1&0x0F)==0x00)
		temp4 = PLCData.BYTE[temp2&0xFFFF];
	enable<<=1;
	if(temp3==temp4)
		enable|=0x01;
	return  enable;
}
vu32  AND_W_E(vu16 P,vu32 enable)	//ANDW=//0x92
{
	u8 temp1 = PLC_PROG_NEW[P];
	u32 temp2 = PLC_PROG_NEW[(P+1)];
	u16 temp3 = 0;
	u16 temp4 = 0;
	if((temp1>>4)==0x04)
		temp3 = temp2>>16;
	else if((temp1>>4)==0x00)
		temp3 = GET_U16_FROM(temp2>>16);
	if((temp1&0x0F)==0x04)
		temp4 = temp2&0xFFFF;
	else if((temp1&0x0F)==0x00)
		temp4 = GET_U16_FROM(temp2&0xFFFF);
	if(temp3!=temp4)
		enable &= 0xFFFFFFFE;
	return  enable;
}
vu32  AND_B_E(vu16 P,vu32 enable)	//ANDB=//0x93
{
	u8 temp1 = PLC_PROG_NEW[P];
	u32 temp2 = PLC_PROG_NEW[(P+1)];
	u8 temp3 = 0;
	u8 temp4 = 0;
	if((temp1>>4)==0x04)
		temp3 = temp2>>16;
	else if((temp1>>4)==0x00)
		temp3 = PLCData.BYTE[temp2>>16];
	if((temp1&0x0F)==0x04)
		temp4 = temp2&0xFFFF;
	else if((temp1&0x0F)==0x00)
		temp4 = PLCData.BYTE[temp2&0xFFFF];
	if(temp3!=temp4)
		enable &= 0xFFFFFFFE;
	return  enable;	
}
vu32  OR_W_E(vu16 P,vu32 enable)		//ORW=//0x94
{
	u8 temp1 = PLC_PROG_NEW[P];
	u32 temp2 = PLC_PROG_NEW[(P+1)];
	u16 temp3 = 0;
	u16 temp4 = 0;
	if((temp1>>4)==0x04)
		temp3 = temp2>>16;
	else if((temp1>>4)==0x00)
		temp3 = GET_U16_FROM(temp2>>16);
	if((temp1&0x0F)==0x04)
		temp4 = temp2&0xFFFF;
	else if((temp1&0x0F)==0x00)
		temp4 = GET_U16_FROM(temp2&0xFFFF);
	if(temp3==temp4)
		enable|=0x01;
	return  enable;
}
vu32  OR_B_E(vu16 P,vu32 enable)		//ORB=//0x95
{
	u8 temp1 = PLC_PROG_NEW[P];
	u32 temp2 = PLC_PROG_NEW[(P+1)];
	u8 temp3 = 0;
	u8 temp4 = 0;
	if((temp1>>4)==0x04)
		temp3 = temp2>>16;
	else if((temp1>>4)==0x00)
		temp3 = PLCData.BYTE[temp2>>16];
	if((temp1&0x0F)==0x04)
		temp4 = temp2&0xFFFF;
	else if((temp1&0x0F)==0x00)
		temp4 = PLCData.BYTE[temp2&0xFFFF];
	if(temp3==temp4)
		enable|=0x01;
	return  enable;	
}

vu32  LD_W_LTE(vu16 P,vu32 enable)	//LDW<=//0x96
{
	u8 temp1 = PLC_PROG_NEW[P];
	u32 temp2 = PLC_PROG_NEW[(P+1)];
	u16 temp3 = 0;
	u16 temp4 = 0;
	if((temp1>>4)==0x04)
		temp3 = temp2>>16;
	else if((temp1>>4)==0x00)
		temp3 = GET_U16_FROM(temp2>>16);
	if((temp1&0x0F)==0x04)
		temp4 = temp2&0xFFFF;
	else if((temp1&0x0F)==0x00)
		temp4 = GET_U16_FROM(temp2&0xFFFF);
	enable<<=1;
	if((signed short int)temp3<=(signed short int)temp4)
		enable|=0x01;
	return  enable;
}
vu32  LD_B_LTE(vu16 P,vu32 enable)	//LDB<=//0x97
{
	u8 temp1 = PLC_PROG_NEW[P];
	u32 temp2 = PLC_PROG_NEW[(P+1)];
	u8 temp3 = 0;
	u8 temp4 = 0;
	if((temp1>>4)==0x04)
		temp3 = temp2>>16;
	else if((temp1>>4)==0x00)
		temp3 = PLCData.BYTE[temp2>>16];
	if((temp1&0x0F)==0x04)
		temp4 = temp2&0xFFFF;
	else if((temp1&0x0F)==0x00)
		temp4 = PLCData.BYTE[temp2&0xFFFF];
	enable<<=1;
	if(temp3<=temp4)
		enable|=0x01;
	return  enable;	
}
vu32  LD_W_GTE(vu16 P,vu32 enable)	//LDW>=//0x98
{
	u8 temp1 = PLC_PROG_NEW[P];
	u32 temp2 = PLC_PROG_NEW[(P+1)];
	u16 temp3 = 0;
	u16 temp4 = 0;
	if((temp1>>4)==0x04)
		temp3 = temp2>>16;
	else if((temp1>>4)==0x00)
		temp3 = GET_U16_FROM(temp2>>16);
	if((temp1&0x0F)==0x04)
		temp4 = temp2&0xFFFF;
	else if((temp1&0x0F)==0x00)
		temp4 = GET_U16_FROM(temp2&0xFFFF);
	enable<<=1;
	if((signed short int)temp3>=(signed short int)temp4)
		enable|=0x01;
	return  enable;
}
vu32  LD_B_GTE(vu16 P,vu32 enable)	//LDB>=//0x99
{
	u8 temp1 = PLC_PROG_NEW[P];
	u32 temp2 = PLC_PROG_NEW[(P+1)];
	u8 temp3 = 0;
	u8 temp4 = 0;
	if((temp1>>4)==0x04)
		temp3 = temp2>>16;
	else if((temp1>>4)==0x00)
		temp3 = PLCData.BYTE[temp2>>16];
	if((temp1&0x0F)==0x04)
		temp4 = temp2&0xFFFF;
	else if((temp1&0x0F)==0x00)
		temp4 = PLCData.BYTE[temp2&0xFFFF];
	enable<<=1;
	if(temp3>=temp4)
		enable|=0x01;
	return  enable;	
}

vu32  AND_W_LTE(vu16 P,vu32 enable)	//ANDW<=//0x9A
{
	u8 temp1 = PLC_PROG_NEW[P];
	u32 temp2 = PLC_PROG_NEW[(P+1)];
	u16 temp3 = 0;
	u16 temp4 = 0;
	if((temp1>>4)==0x04)
		temp3 = temp2>>16;
	else if((temp1>>4)==0x00)
		temp3 = GET_U16_FROM(temp2>>16);
	if((temp1&0x0F)==0x04)
		temp4 = temp2&0xFFFF;
	else if((temp1&0x0F)==0x00)
		temp4 = GET_U16_FROM(temp2&0xFFFF);
	if((signed short int)temp3 > (signed short int)temp4)
		enable&=0xFFFFFFFE;
	return  enable;
}
vu32  AND_B_LTE(vu16 P,vu32 enable)	//ANDB<=//0x9B
{
	u8 temp1 = PLC_PROG_NEW[P];
	u32 temp2 = PLC_PROG_NEW[(P+1)];
	u8 temp3 = 0;
	u8 temp4 = 0;
	if((temp1>>4)==0x04)
		temp3 = temp2>>16;
	else if((temp1>>4)==0x00)
		temp3 = PLCData.BYTE[temp2>>16];
	if((temp1&0x0F)==0x04)
		temp4 = temp2&0xFFFF;
	else if((temp1&0x0F)==0x00)
		temp4 = PLCData.BYTE[temp2&0xFFFF];
	if(temp3 > temp4)
		enable&=0xFFFFFFFE;
	return  enable;	
}
vu32  AND_W_GTE(vu16 P,vu32 enable)	//ANDW>=//0x9C
{
	u8 temp1 = PLC_PROG_NEW[P];
	u32 temp2 = PLC_PROG_NEW[(P+1)];
	u16 temp3 = 0;
	u16 temp4 = 0;
	if((temp1>>4)==0x04)
		temp3 = temp2>>16;
	else if((temp1>>4)==0x00)
		temp3 = GET_U16_FROM(temp2>>16);
	if((temp1&0x0F)==0x04)
		temp4 = temp2&0xFFFF;
	else if((temp1&0x0F)==0x00)
		temp4 = GET_U16_FROM(temp2&0xFFFF);
	if((signed short int)temp3 < (signed short int)temp4)
		enable&=0xFFFFFFFE;
	return  enable;
}
vu32  AND_B_GTE(vu16 P,vu32 enable)	//ANDB>=//0x9D
{
	u8 temp1 = PLC_PROG_NEW[P];
	u32 temp2 = PLC_PROG_NEW[(P+1)];
	u8 temp3 = 0;
	u8 temp4 = 0;
	if((temp1>>4)==0x04)
		temp3 = temp2>>16;
	else if((temp1>>4)==0x00)
		temp3 = PLCData.BYTE[temp2>>16];
	if((temp1&0x0F)==0x04)
		temp4 = temp2&0xFFFF;
	else if((temp1&0x0F)==0x00)
		temp4 = PLCData.BYTE[temp2&0xFFFF];
	if(temp3 < temp4)
		enable&=0xFFFFFFFE;
	return  enable;	
}

vu32  OR_W_LTE(vu16 P,vu32 enable)	//ORW<=//0x9E
{
	u8 temp1 = PLC_PROG_NEW[P];
	u32 temp2 = PLC_PROG_NEW[(P+1)];
	u16 temp3 = 0;
	u16 temp4 = 0;
	if((temp1>>4)==0x04)
		temp3 = temp2>>16;
	else if((temp1>>4)==0x00)
		temp3 = GET_U16_FROM(temp2>>16);
	if((temp1&0x0F)==0x04)
		temp4 = temp2&0xFFFF;
	else if((temp1&0x0F)==0x00)
		temp4 = GET_U16_FROM(temp2&0xFFFF);
	if((signed short int)temp3<=(signed short int)temp4)
		enable|=0x01;
	return  enable;
}
vu32  OR_B_LTE(vu16 P,vu32 enable)	//ORB<=//0x9F
{
	u8 temp1 = PLC_PROG_NEW[P];
	u32 temp2 = PLC_PROG_NEW[(P+1)];
	u8 temp3 = 0;
	u8 temp4 = 0;
	if((temp1>>4)==0x04)
		temp3 = temp2>>16;
	else if((temp1>>4)==0x00)
		temp3 = PLCData.BYTE[temp2>>16];
	if((temp1&0x0F)==0x04)
		temp4 = temp2&0xFFFF;
	else if((temp1&0x0F)==0x00)
		temp4 = PLCData.BYTE[temp2&0xFFFF];
	if(temp3<=temp4)
		enable|=0x01;
	return  enable;	
}
vu32  OR_W_GTE(vu16 P,vu32 enable)	//ORW>=//0xA0
{
	u8 temp1 = PLC_PROG_NEW[P];
	u32 temp2 = PLC_PROG_NEW[(P+1)];
	u16 temp3 = 0;
	u16 temp4 = 0;
	if((temp1>>4)==0x04)
		temp3 = temp2>>16;
	else if((temp1>>4)==0x00)
		temp3 = GET_U16_FROM(temp2>>16);
	if((temp1&0x0F)==0x04)
		temp4 = temp2&0xFFFF;
	else if((temp1&0x0F)==0x00)
		temp4 = GET_U16_FROM(temp2&0xFFFF);
	if((signed short int)temp3>=(signed short int)temp4)
		enable|=0x01;
	return  enable;
}
vu32  OR_B_GTE(vu16 P,vu32 enable)	//ORB>=//0xA1
{
	u8 temp1 = PLC_PROG_NEW[P];
	u32 temp2 = PLC_PROG_NEW[(P+1)];
	u8 temp3 = 0;
	u8 temp4 = 0;
	if((temp1>>4)==0x04)
		temp3 = temp2>>16;
	else if((temp1>>4)==0x00)
		temp3 = PLCData.BYTE[temp2>>16];
	if((temp1&0x0F)==0x04)
		temp4 = temp2&0xFFFF;
	else if((temp1&0x0F)==0x00)
		temp4 = PLCData.BYTE[temp2&0xFFFF];
	if(temp3>=temp4)
		enable|=0x01;
	return  enable;	
}

vu32  LD_D_E(vu16 P,vu32 enable)		//LDD=//0xA2
{
	u8 temp1 = PLC_PROG_NEW[P];
	u32 temp2 = PLC_PROG_NEW[(P+1)];
	u32 temp3 = PLC_PROG_NEW[(P+2)];
	u32 temp4 = 0;
	u32 temp5 = 0;
	if((temp1>>4)==0x04)
		temp4 = temp2;
	else if((temp1>>4)==0x00)
		temp4 = GET_U32_FROM(temp2&0xFFFF);
	if((temp1&0x0F)==0x04)
		temp5 = temp3;
	else if((temp1&0x0F)==0x00)
		temp5 = GET_U32_FROM(temp3&0xFFFF);
	enable<<=1;
	if(temp4==temp5)
		enable|=0x01;
	return  enable;	
}
vu32  LD_D_LTE(vu16 P,vu32 enable)	//LDD<=//0xA3
{
	u8 temp1 = PLC_PROG_NEW[P];
	u32 temp2 = PLC_PROG_NEW[(P+1)];
	u32 temp3 = PLC_PROG_NEW[(P+2)];
	u32 temp4 = 0;
	u32 temp5 = 0;
	if((temp1>>4)==0x04)
		temp4 = temp2;
	else if((temp1>>4)==0x00)
		temp4 = GET_U32_FROM(temp2&0xFFFF);
	if((temp1&0x0F)==0x04)
		temp5 = temp3;
	else if((temp1&0x0F)==0x00)
		temp5 = GET_U32_FROM(temp3&0xFFFF);
	enable<<=1;
	if((signed long int)temp4<=(signed long int)temp5)
		enable|=0x01;
	return  enable;		
}
vu32  LD_D_GTE(vu16 P,vu32 enable)	//LDD>=//0xA4
{
	u8 temp1 = PLC_PROG_NEW[P];
	u32 temp2 = PLC_PROG_NEW[(P+1)];
	u32 temp3 = PLC_PROG_NEW[(P+2)];
	u32 temp4 = 0;
	u32 temp5 = 0;
	if((temp1>>4)==0x04)
		temp4 = temp2;
	else if((temp1>>4)==0x00)
		temp4 = GET_U32_FROM(temp2&0xFFFF);
	if((temp1&0x0F)==0x04)
		temp5 = temp3;
	else if((temp1&0x0F)==0x00)
		temp5 = GET_U32_FROM(temp3&0xFFFF);
	enable<<=1;
	if((signed long int)temp4>=(signed long int)temp5)
		enable|=0x01;
	return  enable;		
}

vu32  AND_D_E(vu16 P,vu32 enable)	//ANDD=//0xB5
{
	u8 temp1 = PLC_PROG_NEW[P];
	u32 temp2 = PLC_PROG_NEW[(P+1)];
	u32 temp3 = PLC_PROG_NEW[(P+2)];
	u32 temp4 = 0;
	u32 temp5 = 0;
	if((temp1>>4)==0x04)
		temp4 = temp2;
	else if((temp1>>4)==0x00)
		temp4 = GET_U32_FROM(temp2&0xFFFF);
	if((temp1&0x0F)==0x04)
		temp5 = temp3;
	else if((temp1&0x0F)==0x00)
		temp5 = GET_U32_FROM(temp3&0xFFFF);
	if(temp4!=temp5)
		enable&=0xFFFFFFFE;
	return  enable;		
}
vu32  AND_D_LTE(vu16 P,vu32 enable)	//ANDD<=//0xB6
{
	u8 temp1 = PLC_PROG_NEW[P];
	u32 temp2 = PLC_PROG_NEW[(P+1)];
	u32 temp3 = PLC_PROG_NEW[(P+2)];
	u32 temp4 = 0;
	u32 temp5 = 0;
	if((temp1>>4)==0x04)
		temp4 = temp2;
	else if((temp1>>4)==0x00)
		temp4 = GET_U32_FROM(temp2&0xFFFF);
	if((temp1&0x0F)==0x04)
		temp5 = temp3;
	else if((temp1&0x0F)==0x00)
		temp5 = GET_U32_FROM(temp3&0xFFFF);
	if((signed long int)temp4 > (signed long int)temp5)
		enable&=0xFFFFFFFE;
	return  enable;		
}
vu32  AND_D_GTE(vu16 P,vu32 enable)	//ANDD>=//0xB7
{
	u8 temp1 = PLC_PROG_NEW[P];
	u32 temp2 = PLC_PROG_NEW[(P+1)];
	u32 temp3 = PLC_PROG_NEW[(P+2)];
	u32 temp4 = 0;
	u32 temp5 = 0;
	if((temp1>>4)==0x04)
		temp4 = temp2;
	else if((temp1>>4)==0x00)
		temp4 = GET_U32_FROM(temp2&0xFFFF);
	if((temp1&0x0F)==0x04)
		temp5 = temp3;
	else if((temp1&0x0F)==0x00)
		temp5 = GET_U32_FROM(temp3&0xFFFF);
	if((signed long int)temp4 < (signed long int)temp5)
		enable&=0xFFFFFFFE;
	return  enable;		
}

vu32  OR_D_E(vu16 P,vu32 enable)		//ORD=//0xC0
{
	u8 temp1 = PLC_PROG_NEW[P];
	u32 temp2 = PLC_PROG_NEW[(P+1)];
	u32 temp3 = PLC_PROG_NEW[(P+2)];
	u32 temp4 = 0;
	u32 temp5 = 0;
	if((temp1>>4)==0x04)
		temp4 = temp2;
	else if((temp1>>4)==0x00)
		temp4 = GET_U32_FROM(temp2&0xFFFF);
	if((temp1&0x0F)==0x04)
		temp5 = temp3;
	else if((temp1&0x0F)==0x00)
		temp5 = GET_U32_FROM(temp3&0xFFFF);
	if(temp4==temp5)
		enable|=0x01;
	return  enable;		
}
vu32  OR_D_LTE(vu16 P,vu32 enable)	//ORD<=//0xC1
{
	u8 temp1 = PLC_PROG_NEW[P];
	u32 temp2 = PLC_PROG_NEW[(P+1)];
	u32 temp3 = PLC_PROG_NEW[(P+2)];
	u32 temp4 = 0;
	u32 temp5 = 0;
	if((temp1>>4)==0x04)
		temp4 = temp2;
	else if((temp1>>4)==0x00)
		temp4 = GET_U32_FROM(temp2&0xFFFF);
	if((temp1&0x0F)==0x04)
		temp5 = temp3;
	else if((temp1&0x0F)==0x00)
		temp5 = GET_U32_FROM(temp3&0xFFFF);
	if((signed long int)temp4<=(signed long int)temp5)
		enable|=0x01;
	return  enable;		
}
vu32  OR_D_GTE(vu16 P,vu32 enable)	//ORD>=//0xC2
{
	u8 temp1 = PLC_PROG_NEW[P];
	u32 temp2 = PLC_PROG_NEW[(P+1)];
	u32 temp3 = PLC_PROG_NEW[(P+2)];
	u32 temp4 = 0;
	u32 temp5 = 0;
	if((temp1>>4)==0x04)
		temp4 = temp2;
	else if((temp1>>4)==0x00)
		temp4 = GET_U32_FROM(temp2&0xFFFF);
	if((temp1&0x0F)==0x04)
		temp5 = temp3;
	else if((temp1&0x0F)==0x00)
		temp5 = GET_U32_FROM(temp3&0xFFFF);
	if((signed long int)temp4>=(signed long int)temp5)
		enable|=0x01;
	return  enable;		
}




vu32  LD_B_NE(vu16 P,vu32 enable)	//LDB<>//0xFE46
{
	u8 temp1 = PLC_PROG_NEW[P];
	u32 temp2 = PLC_PROG_NEW[(P+1)];
	u8 temp3 = 0;
	u8 temp4 = 0;
	if((temp1>>4)==0x04)
		temp3 = temp2>>16;
	else if((temp1>>4)==0x00)
		temp3 = PLCData.BYTE[temp2>>16];
	if((temp1&0x0F)==0x04)
		temp4 = temp2&0xFFFF;
	else if((temp1&0x0F)==0x00)
		temp4 = PLCData.BYTE[temp2&0xFFFF];
	enable<<=1;
	if(temp3!=temp4)
		enable|=0x01;
	return  enable;	
}
vu32  LD_B_LT(vu16 P,vu32 enable)	//LDB<//0xFE47
{
	u8 temp1 = PLC_PROG_NEW[P];
	u32 temp2 = PLC_PROG_NEW[(P+1)];
	u8 temp3 = 0;
	u8 temp4 = 0;
	if((temp1>>4)==0x04)
		temp3 = temp2>>16;
	else if((temp1>>4)==0x00)
		temp3 = PLCData.BYTE[temp2>>16];
	if((temp1&0x0F)==0x04)
		temp4 = temp2&0xFFFF;
	else if((temp1&0x0F)==0x00)
		temp4 = PLCData.BYTE[temp2&0xFFFF];
	enable<<=1;
	if(temp3 < temp4)
		enable|=0x01;
	return  enable;	
}
vu32  LD_B_GT(vu16 P,vu32 enable)	//LDB>//0xFE48
{
	u8 temp1 = PLC_PROG_NEW[P];
	u32 temp2 = PLC_PROG_NEW[(P+1)];
	u8 temp3 = 0;
	u8 temp4 = 0;
	if((temp1>>4)==0x04)
		temp3 = temp2>>16;
	else if((temp1>>4)==0x00)
		temp3 = PLCData.BYTE[temp2>>16];
	if((temp1&0x0F)==0x04)
		temp4 = temp2&0xFFFF;
	else if((temp1&0x0F)==0x00)
		temp4 = PLCData.BYTE[temp2&0xFFFF];
	enable<<=1;
	if(temp3 > temp4)
		enable|=0x01;
	return  enable;	
}

vu32  AND_B_NE(vu16 P,vu32 enable)	//ANDB<>//0xFE49
{
	u8 temp1 = PLC_PROG_NEW[P];
	u32 temp2 = PLC_PROG_NEW[(P+1)];
	u8 temp3 = 0;
	u8 temp4 = 0;
	if((temp1>>4)==0x04)
		temp3 = temp2>>16;
	else if((temp1>>4)==0x00)
		temp3 = PLCData.BYTE[temp2>>16];
	if((temp1&0x0F)==0x04)
		temp4 = temp2&0xFFFF;
	else if((temp1&0x0F)==0x00)
		temp4 = PLCData.BYTE[temp2&0xFFFF];
	if(temp3==temp4)
		enable&=0xFFFFFFFE;
	return  enable;	
}
vu32  AND_B_LT(vu16 P,vu32 enable)	//ANDB<//0xFE4A
{
	u8 temp1 = PLC_PROG_NEW[P];
	u32 temp2 = PLC_PROG_NEW[(P+1)];
	u8 temp3 = 0;
	u8 temp4 = 0;
	if((temp1>>4)==0x04)
		temp3 = temp2>>16;
	else if((temp1>>4)==0x00)
		temp3 = PLCData.BYTE[temp2>>16];
	if((temp1&0x0F)==0x04)
		temp4 = temp2&0xFFFF;
	else if((temp1&0x0F)==0x00)
		temp4 = PLCData.BYTE[temp2&0xFFFF];
	if(temp3>=temp4)
		enable&=0xFFFFFFFE;
	return  enable;	
}
vu32  AND_B_GT(vu16 P,vu32 enable)	//ANDB>//0xFE4B
{
	u8 temp1 = PLC_PROG_NEW[P];
	u32 temp2 = PLC_PROG_NEW[(P+1)];
	u8 temp3 = 0;
	u8 temp4 = 0;
	if((temp1>>4)==0x04)
		temp3 = temp2>>16;
	else if((temp1>>4)==0x00)
		temp3 = PLCData.BYTE[temp2>>16];
	if((temp1&0x0F)==0x04)
		temp4 = temp2&0xFFFF;
	else if((temp1&0x0F)==0x00)
		temp4 = PLCData.BYTE[temp2&0xFFFF];
	if(temp3<=temp4)
		enable&=0xFFFFFFFE;
	return  enable;	
}

vu32  OR_B_NE(vu16 P,vu32 enable)	//ORB<>//0xFE4C
{
	u8 temp1 = PLC_PROG_NEW[P];
	u32 temp2 = PLC_PROG_NEW[(P+1)];
	u8 temp3 = 0;
	u8 temp4 = 0;
	if((temp1>>4)==0x04)
		temp3 = temp2>>16;
	else if((temp1>>4)==0x00)
		temp3 = PLCData.BYTE[temp2>>16];
	if((temp1&0x0F)==0x04)
		temp4 = temp2&0xFFFF;
	else if((temp1&0x0F)==0x00)
		temp4 = PLCData.BYTE[temp2&0xFFFF];
	if(temp3!=temp4)
		enable|=0x01;
	return  enable;	
}
vu32  OR_B_LT(vu16 P,vu32 enable)	//ORB<//0xFE4D
{
	u8 temp1 = PLC_PROG_NEW[P];
	u32 temp2 = PLC_PROG_NEW[(P+1)];
	u8 temp3 = 0;
	u8 temp4 = 0;
	if((temp1>>4)==0x04)
		temp3 = temp2>>16;
	else if((temp1>>4)==0x00)
		temp3 = PLCData.BYTE[temp2>>16];
	if((temp1&0x0F)==0x04)
		temp4 = temp2&0xFFFF;
	else if((temp1&0x0F)==0x00)
		temp4 = PLCData.BYTE[temp2&0xFFFF];
	if(temp3 < temp4)
		enable|=0x01;
	return  enable;	
}
vu32  OR_B_GT(vu16 P,vu32 enable)	//ORB>//0xFE4E
{
	u8 temp1 = PLC_PROG_NEW[P];
	u32 temp2 = PLC_PROG_NEW[(P+1)];
	u8 temp3 = 0;
	u8 temp4 = 0;
	if((temp1>>4)==0x04)
		temp3 = temp2>>16;
	else if((temp1>>4)==0x00)
		temp3 = PLCData.BYTE[temp2>>16];
	if((temp1&0x0F)==0x04)
		temp4 = temp2&0xFFFF;
	else if((temp1&0x0F)==0x00)
		temp4 = PLCData.BYTE[temp2&0xFFFF];
	if(temp3 > temp4)
		enable|=0x01;
	return  enable;	
}

vu32  LD_W_NE(vu16 P,vu32 enable)	//LDW<>//0xFE4F
{
	u8 temp1 = PLC_PROG_NEW[P];
	u32 temp2 = PLC_PROG_NEW[(P+1)];
	u16 temp3 = 0;
	u16 temp4 = 0;
	if((temp1>>4)==0x04)
		temp3 = temp2>>16;
	else if((temp1>>4)==0x00)
		temp3 = GET_U16_FROM(temp2>>16);
	if((temp1&0x0F)==0x04)
		temp4 = temp2&0xFFFF;
	else if((temp1&0x0F)==0x00)
		temp4 = GET_U16_FROM(temp2&0xFFFF);
	enable<<=1;
	if(temp3!=temp4)
		enable|=0x01;
	return  enable;
}
vu32  LD_W_LT(vu16 P,vu32 enable)	//LDW<//0xFE50
{
	u8 temp1 = PLC_PROG_NEW[P];
	u32 temp2 = PLC_PROG_NEW[(P+1)];
	u16 temp3 = 0;
	u16 temp4 = 0;
	if((temp1>>4)==0x04)
		temp3 = temp2>>16;
	else if((temp1>>4)==0x00)
		temp3 = GET_U16_FROM(temp2>>16);
	if((temp1&0x0F)==0x04)
		temp4 = temp2&0xFFFF;
	else if((temp1&0x0F)==0x00)
		temp4 = GET_U16_FROM(temp2&0xFFFF);
	enable<<=1;
	if((signed short int)temp3 < (signed short int)temp4)
		enable|=0x01;
	return  enable;
}
vu32  LD_W_GT(vu16 P,vu32 enable)	//LDW>//0xFE51
{
	u8 temp1 = PLC_PROG_NEW[P];
	u32 temp2 = PLC_PROG_NEW[(P+1)];
	u16 temp3 = 0;
	u16 temp4 = 0;
	if((temp1>>4)==0x04)
		temp3 = temp2>>16;
	else if((temp1>>4)==0x00)
		temp3 = GET_U16_FROM(temp2>>16);
	if((temp1&0x0F)==0x04)
		temp4 = temp2&0xFFFF;
	else if((temp1&0x0F)==0x00)
		temp4 = GET_U16_FROM(temp2&0xFFFF);
	enable<<=1;
	if((signed short int)temp3 > (signed short int)temp4)
		enable|=0x01;
	return  enable;
}

vu32  AND_W_NE(vu16 P,vu32 enable)	//ANDW<>//0xFE52
{
	u8 temp1 = PLC_PROG_NEW[P];
	u32 temp2 = PLC_PROG_NEW[(P+1)];
	u16 temp3 = 0;
	u16 temp4 = 0;
	if((temp1>>4)==0x04)
		temp3 = temp2>>16;
	else if((temp1>>4)==0x00)
		temp3 = GET_U16_FROM(temp2>>16);
	if((temp1&0x0F)==0x04)
		temp4 = temp2&0xFFFF;
	else if((temp1&0x0F)==0x00)
		temp4 = GET_U16_FROM(temp2&0xFFFF);
	if(temp3==temp4)
		enable&=0xFFFFFFFE;
	return  enable;
}
vu32  AND_W_LT(vu16 P,vu32 enable)	//ANDW<//0xFE53
{
	u8 temp1 = PLC_PROG_NEW[P];
	u32 temp2 = PLC_PROG_NEW[(P+1)];
	u16 temp3 = 0;
	u16 temp4 = 0;
	if((temp1>>4)==0x04)
		temp3 = temp2>>16;
	else if((temp1>>4)==0x00)
		temp3 = GET_U16_FROM(temp2>>16);
	if((temp1&0x0F)==0x04)
		temp4 = temp2&0xFFFF;
	else if((temp1&0x0F)==0x00)
		temp4 = GET_U16_FROM(temp2&0xFFFF);
	if((signed short int)temp3>=(signed short int)temp4)
		enable&=0xFFFFFFFE;
	return  enable;
}
vu32  AND_W_GT(vu16 P,vu32 enable)	//ANDW>//0xFE54
{
	u8 temp1 = PLC_PROG_NEW[P];
	u32 temp2 = PLC_PROG_NEW[(P+1)];
	u16 temp3 = 0;
	u16 temp4 = 0;
	if((temp1>>4)==0x04)
		temp3 = temp2>>16;
	else if((temp1>>4)==0x00)
		temp3 = GET_U16_FROM(temp2>>16);
	if((temp1&0x0F)==0x04)
		temp4 = temp2&0xFFFF;
	else if((temp1&0x0F)==0x00)
		temp4 = GET_U16_FROM(temp2&0xFFFF);
	if((signed short int)temp3<=(signed short int)temp4)
		enable&=0xFFFFFFFE;
	return  enable;
}

vu32  OR_W_NE(vu16 P,vu32 enable)	//ORW<>//0xFE55
{
	u8 temp1 = PLC_PROG_NEW[P];
	u32 temp2 = PLC_PROG_NEW[(P+1)];
	u16 temp3 = 0;
	u16 temp4 = 0;
	if((temp1>>4)==0x04)
		temp3 = temp2>>16;
	else if((temp1>>4)==0x00)
		temp3 = GET_U16_FROM(temp2>>16);
	if((temp1&0x0F)==0x04)
		temp4 = temp2&0xFFFF;
	else if((temp1&0x0F)==0x00)
		temp4 = GET_U16_FROM(temp2&0xFFFF);
	if(temp3!=temp4)
		enable|=0x01;
	return  enable;
}
vu32  OR_W_LT(vu16 P,vu32 enable)	//ORW<//0xFE56
{
	u8 temp1 = PLC_PROG_NEW[P];
	u32 temp2 = PLC_PROG_NEW[(P+1)];
	u16 temp3 = 0;
	u16 temp4 = 0;
	if((temp1>>4)==0x04)
		temp3 = temp2>>16;
	else if((temp1>>4)==0x00)
		temp3 = GET_U16_FROM(temp2>>16);
	if((temp1&0x0F)==0x04)
		temp4 = temp2&0xFFFF;
	else if((temp1&0x0F)==0x00)
		temp4 = GET_U16_FROM(temp2&0xFFFF);
	if((signed short int)temp3 < (signed short int)temp4)
		enable|=0x01;
	return  enable;
}
vu32  OR_W_GT(vu16 P,vu32 enable)	//ORW>//0xFE57
{
	u8 temp1 = PLC_PROG_NEW[P];
	u32 temp2 = PLC_PROG_NEW[(P+1)];
	u16 temp3 = 0;
	u16 temp4 = 0;
	if((temp1>>4)==0x04)
		temp3 = temp2>>16;
	else if((temp1>>4)==0x00)
		temp3 = GET_U16_FROM(temp2>>16);
	if((temp1&0x0F)==0x04)
		temp4 = temp2&0xFFFF;
	else if((temp1&0x0F)==0x00)
		temp4 = GET_U16_FROM(temp2&0xFFFF);
	if((signed short int)temp3 > (signed short int)temp4)
		enable|=0x01;
	return  enable;
}

vu32  LD_D_NE(vu16 P,vu32 enable)	//LDD<>//0xFE58
{
	u8 temp1 = PLC_PROG_NEW[P];
	u32 temp2 = PLC_PROG_NEW[(P+1)];
	u32 temp3 = PLC_PROG_NEW[(P+2)];
	u32 temp4 = 0;
	u32 temp5 = 0;
	if((temp1>>4)==0x04)
		temp4 = temp2;
	else if((temp1>>4)==0x00)
		temp4 = GET_U32_FROM(temp2&0xFFFF);
	if((temp1&0x0F)==0x04)
		temp5 = temp3;
	else if((temp1&0x0F)==0x00)
		temp5 = GET_U32_FROM(temp3&0xFFFF);
	enable<<=1;
	if(temp4!=temp5)
		enable|=0x01;
	return  enable;		
}
vu32  LD_D_LT(vu16 P,vu32 enable)	//LDD<//0xFE59
{
	u8 temp1 = PLC_PROG_NEW[P];
	u32 temp2 = PLC_PROG_NEW[(P+1)];
	u32 temp3 = PLC_PROG_NEW[(P+2)];
	u32 temp4 = 0;
	u32 temp5 = 0;
	if((temp1>>4)==0x04)
		temp4 = temp2;
	else if((temp1>>4)==0x00)
		temp4 = GET_U32_FROM(temp2&0xFFFF);
	if((temp1&0x0F)==0x04)
		temp5 = temp3;
	else if((temp1&0x0F)==0x00)
		temp5 = GET_U32_FROM(temp3&0xFFFF);
	enable<<=1;
	if((signed long int)temp4 < (signed long int)temp5)
		enable|=0x01;
	return  enable;		
}
vu32  LD_D_GT(vu16 P,vu32 enable)	//LDD>//0xFE5A
{
	u8 temp1 = PLC_PROG_NEW[P];
	u32 temp2 = PLC_PROG_NEW[(P+1)];
	u32 temp3 = PLC_PROG_NEW[(P+2)];
	u32 temp4 = 0;
	u32 temp5 = 0;
	if((temp1>>4)==0x04)
		temp4 = temp2;
	else if((temp1>>4)==0x00)
		temp4 = GET_U32_FROM(temp2&0xFFFF);
	if((temp1&0x0F)==0x04)
		temp5 = temp3;
	else if((temp1&0x0F)==0x00)
		temp5 = GET_U32_FROM(temp3&0xFFFF);
	enable<<=1;
	if((signed long int)temp4 > (signed long int)temp5)
		enable|=0x01;
	return  enable;		
}

vu32  AND_D_NE(vu16 P,vu32 enable)	//ANDD<>//0xFE5B
{
	u8 temp1 = PLC_PROG_NEW[P];
	u32 temp2 = PLC_PROG_NEW[(P+1)];
	u32 temp3 = PLC_PROG_NEW[(P+2)];
	u32 temp4 = 0;
	u32 temp5 = 0;
	if((temp1>>4)==0x04)
		temp4 = temp2;
	else if((temp1>>4)==0x00)
		temp4 = GET_U32_FROM(temp2&0xFFFF);
	if((temp1&0x0F)==0x04)
		temp5 = temp3;
	else if((temp1&0x0F)==0x00)
		temp5 = GET_U32_FROM(temp3&0xFFFF);
	if(temp4==temp5)
		enable&=0xFFFFFFFE;
	return  enable;		
}
vu32  AND_D_LT(vu16 P,vu32 enable)	//ANDD<//0xFE5C
{
	u8 temp1 = PLC_PROG_NEW[P];
	u32 temp2 = PLC_PROG_NEW[(P+1)];
	u32 temp3 = PLC_PROG_NEW[(P+2)];
	u32 temp4 = 0;
	u32 temp5 = 0;
	if((temp1>>4)==0x04)
		temp4 = temp2;
	else if((temp1>>4)==0x00)
		temp4 = GET_U32_FROM(temp2&0xFFFF);
	if((temp1&0x0F)==0x04)
		temp5 = temp3;
	else if((temp1&0x0F)==0x00)
		temp5 = GET_U32_FROM(temp3&0xFFFF);
	if((signed long int)temp4>=(signed long int)temp5)
		enable&=0xFFFFFFFE;
	return  enable;		
}
vu32  AND_D_GT(vu16 P,vu32 enable)	//ANDD>//0xFE5D
{
	u8 temp1 = PLC_PROG_NEW[P];
	u32 temp2 = PLC_PROG_NEW[(P+1)];
	u32 temp3 = PLC_PROG_NEW[(P+2)];
	u32 temp4 = 0;
	u32 temp5 = 0;
	if((temp1>>4)==0x04)
		temp4 = temp2;
	else if((temp1>>4)==0x00)
		temp4 = GET_U32_FROM(temp2&0xFFFF);
	if((temp1&0x0F)==0x04)
		temp5 = temp3;
	else if((temp1&0x0F)==0x00)
		temp5 = GET_U32_FROM(temp3&0xFFFF);
	if((signed long int)temp4<=(signed long int)temp5)
		enable&=0xFFFFFFFE;
	return  enable;		
}

vu32  OR_D_NE(vu16 P,vu32 enable)	//ORD<>//0xFE5E
{
	u8 temp1 = PLC_PROG_NEW[P];
	u32 temp2 = PLC_PROG_NEW[(P+1)];
	u32 temp3 = PLC_PROG_NEW[(P+2)];
	u32 temp4 = 0;
	u32 temp5 = 0;
	if((temp1>>4)==0x04)
		temp4 = temp2;
	else if((temp1>>4)==0x00)
		temp4 = GET_U32_FROM(temp2&0xFFFF);
	if((temp1&0x0F)==0x04)
		temp5 = temp3;
	else if((temp1&0x0F)==0x00)
		temp5 = GET_U32_FROM(temp3&0xFFFF);
	if(temp4!=temp5)
		enable|=0x01;
	return  enable;		
}
vu32  OR_D_LT(vu16 P,vu32 enable)	//ORD<//0xFE5F
{
	u8 temp1 = PLC_PROG_NEW[P];
	u32 temp2 = PLC_PROG_NEW[(P+1)];
	u32 temp3 = PLC_PROG_NEW[(P+2)];
	u32 temp4 = 0;
	u32 temp5 = 0;
	if((temp1>>4)==0x04)
		temp4 = temp2;
	else if((temp1>>4)==0x00)
		temp4 = GET_U32_FROM(temp2&0xFFFF);
	if((temp1&0x0F)==0x04)
		temp5 = temp3;
	else if((temp1&0x0F)==0x00)
		temp5 = GET_U32_FROM(temp3&0xFFFF);
	if((signed long int)temp4 < (signed long int)temp5)
		enable|=0x01;
	return  enable;		
}
vu32  OR_D_GT(vu16 P,vu32 enable)	//ORD>//0xFE60
{
	u8 temp1 = PLC_PROG_NEW[P];
	u32 temp2 = PLC_PROG_NEW[(P+1)];
	u32 temp3 = PLC_PROG_NEW[(P+2)];
	u32 temp4 = 0;
	u32 temp5 = 0;
	if((temp1>>4)==0x04)
		temp4 = temp2;
	else if((temp1>>4)==0x00)
		temp4 = GET_U32_FROM(temp2&0xFFFF);
	if((temp1&0x0F)==0x04)
		temp5 = temp3;
	else if((temp1&0x0F)==0x00)
		temp5 = GET_U32_FROM(temp3&0xFFFF);
	if((signed long int)temp4 > (signed long int)temp5)
		enable|=0x01;
	return  enable;		
}







