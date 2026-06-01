





#include "public.h"
#include "about_plc_run.h"


void PLC_Run(void)//PLC程序代码执行
{
	vu16 NEXT_STEP_STACK[8];//FOR指令的下一指令步号、NEXT指令返回的指令步号
	vu32 NEXT_JIEDIAN_STACK[8];//由NEXT指令返回的、对应FOR指令下一指令位置的接点序号
	vu16 RET_STEP_STACK[8];//CALL指令调用子程序前保存的、由RET指令执行时返回的指令步号栈区
	vu32 RET_JIEDIAN_STACK[8];//由RET指令返回的、对应CALL指令紧跟位置的接点序号
	vu16 SBR_DEPTH=0;//当前子程序嵌套深度，等于0说明在子程序外
	vu16 FOR_DEPTH=0;//当前FOR循环嵌套深度，等于0说明在FOR循环外
	vu16 FOR_NEXT_FLAG=0;//FOR循环执行标志
	vu32 STEP_THIS;//正在ON执行的STEP步过程号
	vu16 STEP_FLAG=0;//进入STEP步过程程序区标志
	
	vu32 MC_BIT=1;
	vu32 ACC_BIT=0;
	vu32 STACK=0;
	vu32 CODE_PC=0;/////////////////////////////////////////////////////////////////
	vu32 STEP0=0;
	vu32 STEP1=0;
	vu32 STEP2=0;
	vu32 STEP3=0;
	vu32 JIE_DIAN=JIEDIAN_START;	
	vu8  NOP_CNT=0;
LOOP:
	PLCData.W.ENABLE.BYTE[(CODE_PC>>3)] |= 1<<(CODE_PC&0x07);
	STEP0=PLC_PROG_NEW[CODE_PC];
	switch(STEP0>>24)
	{
		case 0x00://LD BITnn
		{
			STEP2=PLCData.BYTE[(STEP0&0xFFFFFF)>>3];//STEP2=PLCData.WORD[((u16)STEP0)>>4];
			STEP2>>=STEP0&0x07;//STEP2>>=STEP0&0x0F;
 			ACC_BIT<<=1;
			ACC_BIT|=(STEP2&0x01);
			CODE_PC++;
			goto LOOP;
		}
		case 0x01://LDN BITnn
		{
			STEP2=PLCData.BYTE[(STEP0&0xFFFFFF)>>3];//STEP2=PLCData.WORD[((u16)STEP0)>>4];
			STEP2>>=STEP0&0x07;//STEP2>>=STEP0&0x0F;
			ACC_BIT<<=1;
			ACC_BIT|=(~STEP2)&0x01;
			CODE_PC++;
			goto LOOP;
		}
		case 0x02://AND BITnn//A bit
		{
			STEP2=PLCData.BYTE[(STEP0&0xFFFFFF)>>3];//STEP2=PLCData.WORD[((u16)STEP0)>>4];
			STEP2>>=STEP0&0x07;//STEP2>>=STEP0&0x0F;
			ACC_BIT&=(STEP2|0xFFFFFFFE);
			CODE_PC++;
			goto LOOP;
		}
		case 0x03://ANDN BITnn//AN bit
		{
			STEP2=PLCData.BYTE[(STEP0&0xFFFFFF)>>3];//STEP2=PLCData.WORD[((u16)STEP0)>>4];
			STEP2>>=STEP0&0x07;//STEP2>>=STEP0&0x0F;
			ACC_BIT&=(~STEP2)|0xFFFFFFFE;
			CODE_PC++;
			goto LOOP;
		}
		case 0x04://OR BITnn//O bit
		{
			STEP2=PLCData.BYTE[(STEP0&0xFFFFFF)>>3];//STEP2=PLCData.WORD[((u16)STEP0)>>4];
			STEP2>>=STEP0&0x07;//STEP2>>=STEP0&0x0F;
			ACC_BIT|=(STEP2&0x01);
			CODE_PC++;
			goto LOOP;
		}
		case 0x05://ORN BITnn//ON  bit
		{
			STEP2=PLCData.BYTE[(STEP0&0xFFFFFF)>>3];//STEP2=PLCData.WORD[((u16)STEP0)>>4];
			STEP2>>=STEP0&0x07;//STEP2>>=STEP0&0x0F;
			ACC_BIT|=(~STEP2)&0x01;
			CODE_PC++;
			goto LOOP;
		}
		case 0x06://OUT BITnn//= bit
		{
			STEP1=STEP0&0xFFFFFF;
			if(ACC_BIT&MC_BIT&0x01)
				PLC_BIT_ON(STEP1);
			else
				PLC_BIT_OFF(STEP1);
			CODE_PC++;
   			goto LOOP;
		}
		case 0x07://LDI Im.n
		{
			STEP2=PLCData.BYTE[(STEP0&0xFFFFFF)>>3];//STEP2=PLCData.WORD[((u16)STEP0)>>4];
			STEP2>>=STEP0&0x07;//STEP2>>=STEP0&0x0F;
 			ACC_BIT<<=1;
			ACC_BIT|=(STEP2&0x01);
			CODE_PC++;
			goto LOOP;
		}
		case 0x08://LDNI Im.n
		{
			STEP2=PLCData.BYTE[(STEP0&0xFFFFFF)>>3];//STEP2=PLCData.WORD[((u16)STEP0)>>4];
			STEP2>>=STEP0&0x07;//STEP2>>=STEP0&0x0F;
			ACC_BIT<<=1;
			ACC_BIT|=(~STEP2)&0x01;
			CODE_PC++;
			goto LOOP;
		}
		case 0x09://ANDI Im.n
		{
			STEP2=PLCData.BYTE[(STEP0&0xFFFFFF)>>3];//STEP2=PLCData.WORD[((u16)STEP0)>>4];
			STEP2>>=STEP0&0x07;//STEP2>>=STEP0&0x0F;
			ACC_BIT&=(STEP2|0xFFFFFFFE);
			CODE_PC++;
			goto LOOP;
		}
		case 0x0A://ANDNI Im.n
		{
			STEP2=PLCData.BYTE[(STEP0&0xFFFFFF)>>3];//STEP2=PLCData.WORD[((u16)STEP0)>>4];
			STEP2>>=STEP0&0x07;//STEP2>>=STEP0&0x0F;
			ACC_BIT&=(~STEP2)|0xFFFFFFFE;
			CODE_PC++;
			goto LOOP;
		}
		case 0x0B://ORI Im.n
		{
			STEP2=PLCData.BYTE[(STEP0&0xFFFFFF)>>3];//STEP2=PLCData.WORD[((u16)STEP0)>>4];
			STEP2>>=STEP0&0x07;//STEP2>>=STEP0&0x0F;
			ACC_BIT|=(STEP2&0x01);
			CODE_PC++;
			goto LOOP;
		}
		case 0x0C://ORNI Im.n
		{
			STEP2=PLCData.BYTE[(STEP0&0xFFFFFF)>>3];//STEP2=PLCData.WORD[((u16)STEP0)>>4];
			STEP2>>=STEP0&0x07;//STEP2>>=STEP0&0x0F;
			ACC_BIT|=(~STEP2)&0x01;
			CODE_PC++;
			goto LOOP;
		}
		case 0x0D://OUTI Qm.n
		{
			STEP1=STEP0&0xFFFFFF;
			if(ACC_BIT&MC_BIT&0x01)
				PLC_BIT_ON(STEP1);
			else
				PLC_BIT_OFF(STEP1);
			CODE_PC++;
   			goto LOOP;
		}
		
		
		case 0x90:ACC_BIT=LD_W_E(CODE_PC,ACC_BIT); 		CODE_PC+=2;goto LOOP;//LDW=
		case 0x91:ACC_BIT=LD_B_E(CODE_PC,ACC_BIT); 		CODE_PC+=2;goto LOOP;//LDB=
		case 0x92:ACC_BIT=AND_W_E(CODE_PC,ACC_BIT); 	CODE_PC+=2;goto LOOP;//ANDW=
		case 0x93:ACC_BIT=AND_B_E(CODE_PC,ACC_BIT); 	CODE_PC+=2;goto LOOP;//ANDB=
		case 0x94:ACC_BIT=OR_W_E(CODE_PC,ACC_BIT); 		CODE_PC+=2;goto LOOP;//ORW=
		case 0x95:ACC_BIT=OR_B_E(CODE_PC,ACC_BIT); 		CODE_PC+=2;goto LOOP;//ORB=
		case 0x96:ACC_BIT=LD_W_LTE(CODE_PC,ACC_BIT); 	CODE_PC+=2;goto LOOP;//LDW<=
		case 0x97:ACC_BIT=LD_B_LTE(CODE_PC,ACC_BIT); 	CODE_PC+=2;goto LOOP;//LDB<=
		case 0x98:ACC_BIT=LD_W_GTE(CODE_PC,ACC_BIT);	CODE_PC+=2;goto LOOP;//LDW>=
		case 0x99:ACC_BIT=LD_B_GTE(CODE_PC,ACC_BIT); 	CODE_PC+=2;goto LOOP;//LDB>=
		case 0x9A:ACC_BIT=AND_W_LTE(CODE_PC,ACC_BIT); 	CODE_PC+=2;goto LOOP;//ANDW<=
		case 0x9B:ACC_BIT=AND_B_LTE(CODE_PC,ACC_BIT); 	CODE_PC+=2;goto LOOP;//ANDB<=
		case 0x9C:ACC_BIT=AND_W_GTE(CODE_PC,ACC_BIT); 	CODE_PC+=2;goto LOOP;//ANDW>=
		case 0x9D:ACC_BIT=AND_B_GTE(CODE_PC,ACC_BIT); 	CODE_PC+=2;goto LOOP;//ANDB>=
		case 0x9E:ACC_BIT=OR_W_LTE(CODE_PC,ACC_BIT); 	CODE_PC+=2;goto LOOP;//ORW<=
		case 0x9F:ACC_BIT=OR_B_LTE(CODE_PC,ACC_BIT); 	CODE_PC+=2;goto LOOP;//ORB<=
		case 0xA0:ACC_BIT=OR_W_GTE(CODE_PC,ACC_BIT); 	CODE_PC+=2;goto LOOP;//ORW>=
		case 0xA1:ACC_BIT=OR_B_GTE(CODE_PC,ACC_BIT); 	CODE_PC+=2;goto LOOP;//ORB>=

		case 0xA2:ACC_BIT=LD_D_E(CODE_PC,ACC_BIT); 		CODE_PC+=3;goto LOOP;//LDD=
		case 0xA3:ACC_BIT=LD_D_LTE(CODE_PC,ACC_BIT); 	CODE_PC+=3;goto LOOP;//LDD<=
		case 0xA4:ACC_BIT=LD_D_GTE(CODE_PC,ACC_BIT); 	CODE_PC+=3;goto LOOP;//LDD>=
		case 0xA5:if(ACC_BIT&MC_BIT&0x01){}						CODE_PC++;goto LOOP;//WDR//监视看门狗复位		
		case 0xA6:TON(CODE_PC,ACC_BIT&MC_BIT&0x01);				CODE_PC+=2;goto LOOP;//TON接通延时定时器
		case 0xA7:TONR(CODE_PC,ACC_BIT&MC_BIT&0x01);			CODE_PC+=2;goto LOOP;//TONR有记忆接通延时定时器
		case 0xA8:if(MC_BIT&0x01)CTU(CODE_PC,ACC_BIT);			CODE_PC+=2;goto LOOP;//CTU
		case 0xA9:if(MC_BIT&0x01)CTUD(CODE_PC,ACC_BIT);			CODE_PC+=2;goto LOOP;//CTUD
		
		case 0xAA:if(ACC_BIT&MC_BIT&0x01)ADD_I(CODE_PC);		CODE_PC+=2;goto LOOP;//ADD_I
		case 0xAB:if(ACC_BIT&MC_BIT&0x01)ADD_DI(CODE_PC);		CODE_PC+=2;goto LOOP;//ADD_DI
		case 0xAC:if(ACC_BIT&MC_BIT&0x01)SUB_I(CODE_PC);		CODE_PC+=2;goto LOOP;//SUB_I
		case 0xAD:if(ACC_BIT&MC_BIT&0x01)SUB_DI(CODE_PC);		CODE_PC+=2;goto LOOP;//SUB_DI
		case 0xAE:CODE_PC+=2;goto LOOP;//AE 00 80 04 80 06////MUL  VW4,VD6
		case 0xAF:CODE_PC+=2;goto LOOP;//AF 00 80 04 80 06////DIV  VW4,VD6
		
		case 0xB1:if(ACC_BIT&MC_BIT&0x01)INC_W(STEP0);			CODE_PC++;goto LOOP;//INC_W
		case 0xB2:if(ACC_BIT&MC_BIT&0x01)INC_DW(STEP0);			CODE_PC++;goto LOOP;//INC_DW
		case 0xB3:if(ACC_BIT&MC_BIT&0x01)DEC_W(STEP0);			CODE_PC++;goto LOOP;//DEC_W			
		case 0xB4:if(ACC_BIT&MC_BIT&0x01)DEC_DW(STEP0);			CODE_PC++;goto LOOP;//DEC_DW
					
		case 0xB5:ACC_BIT=AND_D_E(CODE_PC,ACC_BIT); 			CODE_PC+=3;goto LOOP;//ANDD=
		case 0xB6:ACC_BIT=AND_D_LTE(CODE_PC,ACC_BIT); 			CODE_PC+=3;goto LOOP;//ANDD<=
		case 0xB7:ACC_BIT=AND_D_GTE(CODE_PC,ACC_BIT);			CODE_PC+=3;goto LOOP;//ANDD>=
		
		case 0xB8:if(ACC_BIT&MC_BIT&0x01)AND_W(CODE_PC);		CODE_PC+=2;goto LOOP;//AND_W
		case 0xB9:if(ACC_BIT&MC_BIT&0x01)AND_DW(CODE_PC);		CODE_PC+=2;goto LOOP;//AND_DW
		case 0xBA:if(ACC_BIT&MC_BIT&0x01)OR_W(CODE_PC);			CODE_PC+=2;goto LOOP;//OR_W
		case 0xBB:if(ACC_BIT&MC_BIT&0x01)OR_DW(CODE_PC);		CODE_PC+=2;goto LOOP;//OR_DW
		case 0xBC:if(ACC_BIT&MC_BIT&0x01)XOR_W(CODE_PC);		CODE_PC+=2;goto LOOP;//XOR_W
		case 0xBD:if(ACC_BIT&MC_BIT&0x01)XOR_DW(CODE_PC);		CODE_PC+=2;goto LOOP;//XOR_DW
		
		case 0xBE:if(ACC_BIT&MC_BIT&0x01)INV_W(STEP0);			CODE_PC++;goto LOOP;//INV_W
		case 0xBF:if(ACC_BIT&MC_BIT&0x01)INV_DW(STEP0);			CODE_PC++;goto LOOP;//INV_DW
		
		case 0xC0:ACC_BIT=OR_D_E(CODE_PC,ACC_BIT); 				CODE_PC+=3;goto LOOP;//ORD=
		case 0xC1:ACC_BIT=OR_D_LTE(CODE_PC,ACC_BIT); 			CODE_PC+=3;goto LOOP;//ORD<=
		case 0xC2:ACC_BIT=OR_D_GTE(CODE_PC,ACC_BIT); 			CODE_PC+=3;goto LOOP;//ORD>=
		case 0xC3://C3 44 04 FF////HDEF  4  255
		
		case 0xC8:CODE_PC++;goto LOOP;//C8 0C 80 14////BCD_I  VW20
		case 0xC9:CODE_PC++;goto LOOP;//C9 0C 80 02////I_BCD  VW2
		case 0xCA://LSCR//装载SCR步//CA 30 01 
		{
			CODE_PC++;
			STEP1=((STEP0&0xFF)>>3)+0x60;
			STEP2=STEP1+0x2BC0;//STEP2=STEP1+0x2C20-0x60;
			STEP3=1<<(STEP0&0x07);
			if(PLCData.BYTE[STEP1]&STEP3)//Sm.nON
			{
				if(PLCData.BYTE[STEP2]&STEP3)//Sm.n置ON后第二周期开始
				{
					STEP_THIS=STEP0&0xFFFF;//正在使能的状态
					MC_BIT=0x01;
					goto LOOP;//ON执行
				}
				else//if((PLCData.BYTE[STEP2]&STEP3)==0)//Sm.n置ON后第一周期
				{
			//		MC_BIT=0x00;
			//		goto LOOP;//OFF执行
					goto STEP_LOOP;//跳过不执行
				}
			}
			else//if((PLCData.BYTE[STEP1]&STEP3)==0)//Sm.n现在OFF
			{
				if(PLCData.BYTE[STEP2]&STEP3)
				{
					MC_BIT=0x00;
					goto LOOP;//OFF执行
				}
				else//if((PLCData.BYTE[STEP2]&STEP3)==0)
				{
					goto STEP_LOOP;//跳过不执行
				}
			}
		}
		case 0xCB://SCRT//SCR步转换//CB 30 01 
		{
			if(ACC_BIT&MC_BIT&0x01)
			{
				STEP1=STEP0&0xFF;
				PLCData.W.BIT.BOOL.S[(STEP1>>3)] |= 1<<(STEP1&0x07);//打开即将转换步
				if(STEP_THIS!=0)
				{
					STEP1=STEP_THIS&0xFF;
					PLCData.W.BIT.BOOL.S[(STEP1>>3)]&=~(1<<(STEP1&0x07));//当前步关闭
					STEP_THIS=0x00;
				}
			}
			CODE_PC++;
			goto LOOP;
		}
		case 0xCC://SCRE//SCR步结束//
		{
			STEP_THIS=0x00;
			CODE_PC++;
			goto LOOP;
		}
		case 0xCE:CODE_PC++;goto LOOP;//CE 44 03 09////ATCH  INT3  9
		case 0xCF:CODE_PC++;goto LOOP;//CF 4C FF////DTCH  255
		case 0xD1:CODE_PC++;goto LOOP;//D1 0C 80 C8////SET_RTC   VB200 
			
		case 0xD0:CODE_PC+=2;goto LOOP;//D0 04 80 C8 03////NETR  VB200 3
		case 0xD2:CODE_PC+=2;goto LOOP;//D2 04 80 64 02////XMT  VB100 2 
		case 0xD7:CODE_PC+=2;goto LOOP;//D7 04 80 50 04////NETW  VB80 4 	
		case 0xD8:if(ACC_BIT&MC_BIT&0x01)MOV_B(CODE_PC);		CODE_PC+=2;goto LOOP;//MOV_B
		case 0xD9:if(ACC_BIT&MC_BIT&0x01)MOV_W(CODE_PC);		CODE_PC+=2;goto LOOP;//MOV_W
		case 0xDA:if(ACC_BIT&MC_BIT&0x01)MOV_DW(CODE_PC);		CODE_PC+=2;goto LOOP;//MOV_DW
		case 0xDB:CODE_PC++;goto LOOP;//DB 0C 80 64////READ_RTC  VB100 
		case 0xEB:CODE_PC+=2;goto LOOP;//EB 04 80 78 01////RCV  VB120 1 
		
		
		case 0xD3://JMP LBLn//跳转至标号
		{
			if(ACC_BIT&MC_BIT&0x01)
			{				
				JIE_DIAN=PLCData.W.LBL_JIEDIAN[(STEP0&0xFF)] + JIEDIAN_START;
				CODE_PC=PLCData.W.LBL_STEP[(STEP0&0xFF)];
				goto LOOP;
			}
			else//if((ACC_BIT&MC_BIT&0x01)==0)//接点断开，程序顺序执行
			{
				CODE_PC++;
				goto LOOP;
			}
		}
		case 0xD4:						//LBLn//跳转目标标号
		case 0xD6:CODE_PC++;goto LOOP;	//SBRn//子程序开始
		case 0xD5:						//CALL SBRn//呼叫子程序//CALL SBRn
		{
			if(ACC_BIT&MC_BIT&0x01)
			{
				if(SBR_DEPTH<8)//CALL-RET已经嵌套次数小于8
				{
					CODE_PC++;
					RET_STEP_STACK[SBR_DEPTH]=CODE_PC;//子程序完成后返回的步号，或者说程序指针
					RET_JIEDIAN_STACK[SBR_DEPTH]=JIE_DIAN;//子程序完成后返回的接点序号
					SBR_DEPTH++;
					JIE_DIAN=PLCData.W.SBR_JIEDIAN[(STEP0&0xFF)] + JIEDIAN_START;//接点序号根据LBL指针改变
					CODE_PC=PLCData.W.SBR_STEP[(STEP0&0xFF)];//程序跳转至标号LBL所指向的步号
					goto LOOP;
				}
				else//if(SBR_DEPTH>=8)//CALL-RET已经嵌套次数大于等于8
				{
					
				}
			}
			else//if((ACC_BIT&MC_BIT&0x01)==0)//接点断开，程序顺序执行
			{
				CODE_PC++;
				goto LOOP;
			}
		}
		case 0xDC:ACC_BIT=((ACC_BIT>>1)&ACC_BIT&0X01)|((ACC_BIT>>1)&0xFFFFFFFE);CODE_PC++;goto LOOP;//ALD//ANB//ANS
		case 0xDD:ACC_BIT=(ACC_BIT&0x01)|(ACC_BIT>>1);	CODE_PC++;goto LOOP;//OLD//ORB//ORS				
		case 0xDE:STACK=(STACK<<1)|(ACC_BIT&0x01);		CODE_PC++;goto LOOP;//LPS
		case 0xDF:ACC_BIT=(ACC_BIT&0xFFFFFFFE)|(STACK&0x01);			CODE_PC++;goto LOOP;//LRD	
		case 0xE0:ACC_BIT=(ACC_BIT&0xFFFFFFFE)|(STACK&0x01);STACK >>= 1;CODE_PC++;goto LOOP;//LPP
		case 0xE1://EU//三菱MEP//	松下DF
		{
			if(ACC_BIT&MC_BIT&0x01)//接点输入ON
			{
				if(PLC_BIT_TEST(SM0_1))//SM0.1//松下R9013//M8002三菱
					ACC_BIT&=0xFFFFFFFE;//接点输出OFF
				else if(PLC_BIT_TEST(JIE_DIAN))//如果上一扫描周期，接点输入状态为ON
					ACC_BIT&=0xFFFFFFFE;//接点输出OFF
				PLC_BIT_ON(JIE_DIAN);//接点输入ON状态记忆
			}
			else//if((ACC_BIT&MC_BIT&0x01)==0)
				PLC_BIT_OFF(JIE_DIAN);//接点OFF状态记忆//接点输入OFF
			JIE_DIAN++;//接点编号加一
			CODE_PC++;
			goto LOOP;
		}
		case 0xE2://ED//三菱MEF//	松下DF/
		{
			if(ACC_BIT&MC_BIT&0x01)//接点输入ON
			{
				ACC_BIT&=0xFFFFFFFE;//接点输出OFF
				PLC_BIT_ON(JIE_DIAN);//接点ON状态记忆
			}
			else//接点输入OFF
			{
				if(PLC_BIT_TEST(JIE_DIAN))//如果上一扫描周期，接点输入状态为ON
					ACC_BIT|=0x01;//接点输出ON
				PLC_BIT_OFF(JIE_DIAN);//接点输入OFF状态记忆
			}
			JIE_DIAN++;
			CODE_PC++;
			goto LOOP;
		}
		case 0xE3:ACC_BIT=(ACC_BIT&0xFFFFFFFE)|(~ACC_BIT&0x01);	CODE_PC++;goto LOOP;//NOT//INV
		
		case 0xE8://NEXT(FOR_NEXT)//循环体结束
		{
			if(FOR_DEPTH>0)
			{
				FOR_DEPTH--;
				JIE_DIAN=NEXT_JIEDIAN_STACK[FOR_DEPTH];
				CODE_PC=NEXT_STEP_STACK[FOR_DEPTH];
				goto LOOP;
			}
		}
		
		case 0xE9://RET//子程序无条件返回
		{
			if(SBR_DEPTH>0)//如果当前子程序嵌套深度大于0，当前在子程序中
			{
				SBR_DEPTH--;//子程序嵌套深度减一
				CODE_PC=RET_STEP_STACK[SBR_DEPTH];
				JIE_DIAN=RET_JIEDIAN_STACK[SBR_DEPTH];//接点序号恢复
				goto LOOP;
			}
			else//if(SBR_DEPTH==0)//否则当前子程序嵌套深度不大于0，当前不在子程序中，
			{//说明该RET指令缺少CALL指令与之对应,出错
			}
		}
		case 0xEA://CRET//子程序条件返回
		{
			if(ACC_BIT&MC_BIT&0x01)
			{
				if(SBR_DEPTH>0)//如果当前子程序嵌套深度大于0，当前在子程序中
				{
					SBR_DEPTH--;//子程序嵌套深度减一
					CODE_PC=RET_STEP_STACK[SBR_DEPTH];
					JIE_DIAN=RET_JIEDIAN_STACK[SBR_DEPTH];//接点序号恢复
					goto LOOP;
				}
				else//if(SBR_DEPTH==0)//否则当前子程序嵌套深度不大于0，当前不在子程序中，
				{//说明该RET指令缺少CALL指令与之对应,出错
				}
			}
			else
			{
				CODE_PC++;
				goto LOOP;
			}
		}
		
		case 0xED:return;//END无条件结束
		case 0xEE://CEND条件结束
		{
			if(ACC_BIT&MC_BIT&0x01)
				return;			
			else
			{
				CODE_PC++;
				goto LOOP;
			}
		}
		case 0xEF:if(ACC_BIT&0x01)SWAP_W(STEP0);		CODE_PC++;goto LOOP;//SWAP_W//高低字节交换
		
		case 0xF0://NOP
		{
			if(NOP_CNT==0)	
				NOP_CNT = STEP0&0xFF;
			else//if(NOP_CNT!=0)
				NOP_CNT--;
			if(NOP_CNT==0)
				CODE_PC++;
			goto LOOP;
		}
		
		case 0xF1:if(ACC_BIT&MC_BIT&0x01)AND_B(CODE_PC);		CODE_PC+=2;goto LOOP;//AND_B
		case 0xF2:if(ACC_BIT&MC_BIT&0x01)OR_B(CODE_PC);			CODE_PC+=2;goto LOOP;//OR_B
		case 0xF3:if(ACC_BIT&MC_BIT&0x01)XOR_B(CODE_PC);		CODE_PC+=2;goto LOOP;//XOR_B
		
		case 0xF4:if(ACC_BIT&MC_BIT&0x01)INV_B(STEP0);			CODE_PC++;goto LOOP;//INV_B
		case 0xF5:if(ACC_BIT&MC_BIT&0x01)INC_B(STEP0);			CODE_PC++;goto LOOP;//INC_B
		case 0xF6:if(ACC_BIT&MC_BIT&0x01)DEC_B(STEP0);			CODE_PC++;goto LOOP;//DEC_B

		
		case 0xF7:CODE_PC++;goto LOOP;//0xF7-AENO//指令完成ENO与操作//
		case 0xF8:
		case 0xF9:
		case 0xFA:CODE_PC+=2;goto LOOP;//FA 00 80 1E 80 64////AD_T_TBL  VW30,VW100
		case 0xFB:CODE_PC+=2;goto LOOP;//FB 00 80 0A 80 14////LIFO  VW10,VW20
		case 0xFC:CODE_PC+=2;goto LOOP;//FC 00 80 14 80 0A////FIFO  VW20,VW10
		case 0xFD:
		
		
		case 0xFE:
		{
			switch((STEP0>>16)&0xFF)
			{
				case 0x09:CODE_PC+=2;goto LOOP;//FE 09 00 80 0A 00 80 14////DECO  VB10  VW20 
				case 0x0A:CODE_PC+=2;goto LOOP;//FE 0A 00 80 14 00 80 0A////ENCO  VW20  VB10
				case 0x0D:CODE_PC++;goto LOOP;//FE 0D 44 00 DE////PLS  222
				case 0x0E:CODE_PC++;goto LOOP;//FE 0E 44 09 FB////HSC  2555 						
				case 0x0F:TOF(CODE_PC,ACC_BIT&MC_BIT&0x01);				CODE_PC+=2;goto LOOP;//TOF关断延时定时器	//FE0F
				case 0x10:if(MC_BIT&0x01)CTD(CODE_PC,ACC_BIT);			CODE_PC+=2;goto LOOP;//CTD//FE10
				
				case 0x11:if(ACC_BIT&MC_BIT&0x01)MUL_DI(CODE_PC);		CODE_PC+=3;goto LOOP;//FE11-MUL_DI//
				case 0x12:if(ACC_BIT&MC_BIT&0x01)MUL_I(CODE_PC);		CODE_PC+=2;goto LOOP;//FE11-MUL_I//
				case 0x13:if(ACC_BIT&MC_BIT&0x01)DIV_DI(CODE_PC);		CODE_PC+=3;goto LOOP;//FE11-DIV_DI//
				case 0x14:if(ACC_BIT&MC_BIT&0x01)DIV_I(CODE_PC);		CODE_PC+=2;goto LOOP;//FE11-DIV_I//
				
				case 0x15:CODE_PC+=3;goto LOOP;////FE 15 00 80 C8 00 80 1E 40 03   ////BLKMOV_D  VD200,VD30,3
				case 0x17:CODE_PC+=3;goto LOOP;////FE 17 00 80 64 00 80 6E 40 03   ////BLKMOV_B  VB100,VB110,3
				case 0x18:CODE_PC+=3;goto LOOP;////FE 18 00 80 64 00 80 78 40 06   ////BLKMOV_W  VW100,VW120,6
				case 0x19:CODE_PC+=3;goto LOOP;////FE 19 00 80 0A 00 87 D0 40 17////FILL_N  VW10,VW2000,23
				case 0x1C:CODE_PC+=3;goto LOOP;////FE 1C 00 80 0A 00 80 C8 00 81 2C////TBL_FIND  VW10,VW200,VW300 
				case 0x1F:if(ACC_BIT&MC_BIT&0x01)SET_BIT(CODE_PC);		CODE_PC+=2;goto LOOP;//FE1F-SET_BIT
				case 0x20:if(ACC_BIT&MC_BIT&0x01)SET_BIT(CODE_PC);		CODE_PC+=2;goto LOOP;//FE20-SETI_Q
				case 0x21:if(ACC_BIT&MC_BIT&0x01)RST_BIT(CODE_PC);		CODE_PC+=2;goto LOOP;//FE21-RST_BIT
				case 0x22:if(ACC_BIT&MC_BIT&0x01)RST_BIT(CODE_PC);		CODE_PC+=2;goto LOOP;//FE22-RST_Q
				
				case 0x25:if(ACC_BIT&MC_BIT&0x01)ROR_B(CODE_PC);		CODE_PC+=2;goto LOOP;//FE25-ROR_B
				case 0x26:if(ACC_BIT&MC_BIT&0x01)ROL_B(CODE_PC);		CODE_PC+=2;goto LOOP;//FE26-ROL_B
				case 0x27:if(ACC_BIT&MC_BIT&0x01)SHR_B(CODE_PC);		CODE_PC+=2;goto LOOP;//FE27-SHR_B
				case 0x28:if(ACC_BIT&MC_BIT&0x01)SHL_B(CODE_PC);		CODE_PC+=2;goto LOOP;//FE28-SHL_B
				case 0x29:if(ACC_BIT&MC_BIT&0x01)ROR_W(CODE_PC);		CODE_PC+=2;goto LOOP;//FE29-ROR_W
				case 0x2A:if(ACC_BIT&MC_BIT&0x01)ROL_W(CODE_PC);		CODE_PC+=2;goto LOOP;//FE2A-ROL_W
				case 0x2B:if(ACC_BIT&MC_BIT&0x01)ROR_DW(CODE_PC);		CODE_PC+=2;goto LOOP;//FE2B-ROR_DW
				case 0x2C:if(ACC_BIT&MC_BIT&0x01)ROL_DW(CODE_PC);		CODE_PC+=2;goto LOOP;//FE2C-ROL_DW
				case 0x2D:if(ACC_BIT&MC_BIT&0x01)SHR_W(CODE_PC);		CODE_PC+=2;goto LOOP;//FE2D-SHR_W
				case 0x2E:if(ACC_BIT&MC_BIT&0x01)SHL_W(CODE_PC);		CODE_PC+=2;goto LOOP;//FE2E-SHL_W
				case 0x2F:if(ACC_BIT&MC_BIT&0x01)SHR_DW(CODE_PC);		CODE_PC+=2;goto LOOP;//FE2F-SHR_DW
				case 0x30:if(ACC_BIT&MC_BIT&0x01)SHL_DW(CODE_PC);		CODE_PC+=2;goto LOOP;//FE30-SHL_DW
				case 0x31:CODE_PC+=2;goto LOOP;//FE 31 00 80 1E 00 80 1E////SEG   VB30  VB30 
				case 0x32:if(ACC_BIT&MC_BIT&0x01)ADD_R(CODE_PC);		CODE_PC+=3;goto LOOP;//FE32-ADD_R//
				case 0x33:if(ACC_BIT&MC_BIT&0x01)SUB_R(CODE_PC);		CODE_PC+=3;goto LOOP;//FE32-SUB_R//
				case 0x34:if(ACC_BIT&MC_BIT&0x01)MUL_R(CODE_PC);		CODE_PC+=3;goto LOOP;//FE32-MUL_R//
				case 0x35:if(ACC_BIT&MC_BIT&0x01)DIV_R(CODE_PC);		CODE_PC+=3;goto LOOP;//FE32-DIV_R//
				case 0x36:CODE_PC+=3;goto LOOP;//FE 36 00 80 14 80 16////DI_R  VD20  VD22
				case 0x37:CODE_PC+=3;goto LOOP;//FE 37 00 80 06 80 08////TRUNC  VD6 VD8
				case 0x43:CODE_PC+=3;goto LOOP;//FE 43 00 80 02 80 04////ROUND  VD2 VD4	
				
				
				case 0x44:CODE_PC+=2;goto LOOP;//FE 44 04 80 5A 05////GET_ADDR  VB90 5 
				case 0x45:CODE_PC+=2;goto LOOP;//FE 45 04 80 3C 06////SET_ADDR  VB60 6 	
				case 0x46:ACC_BIT=LD_B_NE(CODE_PC,ACC_BIT); 	CODE_PC+=2;goto LOOP;//LDB<>
				case 0x47:ACC_BIT=LD_B_LT(CODE_PC,ACC_BIT); 	CODE_PC+=2;goto LOOP;//LDB<
				case 0x48:ACC_BIT=LD_B_GT(CODE_PC,ACC_BIT); 	CODE_PC+=2;goto LOOP;//LDB>

				case 0x49:ACC_BIT=AND_B_NE(CODE_PC,ACC_BIT); 	CODE_PC+=2;goto LOOP;//ANDB<>
				case 0x4A:ACC_BIT=AND_B_LT(CODE_PC,ACC_BIT); 	CODE_PC+=2;goto LOOP;//ANDB<
				case 0x4B:ACC_BIT=AND_B_GT(CODE_PC,ACC_BIT);	CODE_PC+=2;goto LOOP;//ANDB>

				case 0x4C:ACC_BIT=OR_B_NE(CODE_PC,ACC_BIT); 	CODE_PC+=2;goto LOOP;//ORB<>
				case 0x4D:ACC_BIT=OR_B_LT(CODE_PC,ACC_BIT); 	CODE_PC+=2;goto LOOP;//ORB<
				case 0x4E:ACC_BIT=OR_B_GT(CODE_PC,ACC_BIT); 	CODE_PC+=2;goto LOOP;//ORB>

				case 0x4F:ACC_BIT=LD_W_NE(CODE_PC,ACC_BIT); 	CODE_PC+=2;goto LOOP;//LDW<>
				case 0x50:ACC_BIT=LD_W_LT(CODE_PC,ACC_BIT); 	CODE_PC+=2;goto LOOP;//LDW<
				case 0x51:ACC_BIT=LD_W_GT(CODE_PC,ACC_BIT); 	CODE_PC+=2;goto LOOP;//LDW>

				case 0x52:ACC_BIT=AND_W_NE(CODE_PC,ACC_BIT); 	CODE_PC+=2;goto LOOP;//ANDW<>
				case 0x53:ACC_BIT=AND_W_LT(CODE_PC,ACC_BIT); 	CODE_PC+=2;goto LOOP;//ANDW<
				case 0x54:ACC_BIT=AND_W_GT(CODE_PC,ACC_BIT);	CODE_PC+=2;goto LOOP;//ANDW>

				case 0x55:ACC_BIT=OR_W_NE(CODE_PC,ACC_BIT); 	CODE_PC+=2;goto LOOP;//ORW<>
				case 0x56:ACC_BIT=OR_W_LT(CODE_PC,ACC_BIT); 	CODE_PC+=2;goto LOOP;//ORW<
				case 0x57:ACC_BIT=OR_W_GT(CODE_PC,ACC_BIT); 	CODE_PC+=2;goto LOOP;//ORW>

				case 0x58:ACC_BIT=LD_D_NE(CODE_PC,ACC_BIT); 	CODE_PC+=3;goto LOOP;//LDD<>
				case 0x59:ACC_BIT=LD_D_LT(CODE_PC,ACC_BIT); 	CODE_PC+=3;goto LOOP;//LDD<
				case 0x5A:ACC_BIT=LD_D_GT(CODE_PC,ACC_BIT); 	CODE_PC+=3;goto LOOP;//LDD>

				case 0x5B:ACC_BIT=AND_D_NE(CODE_PC,ACC_BIT); 	CODE_PC+=3;goto LOOP;//ANDD<>
				case 0x5C:ACC_BIT=AND_D_LT(CODE_PC,ACC_BIT); 	CODE_PC+=3;goto LOOP;//ANDD<
				case 0x5D:ACC_BIT=AND_D_GT(CODE_PC,ACC_BIT);	CODE_PC+=3;goto LOOP;//ANDD>

				case 0x5E:ACC_BIT=OR_D_NE(CODE_PC,ACC_BIT); 	CODE_PC+=3;goto LOOP;//ORD<>
				case 0x5F:ACC_BIT=OR_D_LT(CODE_PC,ACC_BIT); 	CODE_PC+=3;goto LOOP;//ORD<
				case 0x60:ACC_BIT=OR_D_GT(CODE_PC,ACC_BIT);		CODE_PC+=3;goto LOOP;//ORD>	
				
				case 0x6A:CODE_PC+=2;goto LOOP;//FE 6A 00 80 0A 80 14////B_I  VB10 VW20 
				case 0x6B:CODE_PC+=2;goto LOOP;//FE 6B 00 80 14 80 0A////I_B  VW20 VB10 
				case 0x6C:CODE_PC+=2;goto LOOP;//FE 6C 00 80 14 80 1E////I_DI  VW20 VD30 
				case 0x6D:CODE_PC+=3;goto LOOP;//FE 6D 00 80 1E 80 14////DI_I  VD30  VW20
				case 0x71:CODE_PC+=2;goto LOOP;//FE 71 00 00 0C 80 C8////MOV_BIR  IB12,VB200
				case 0x72:CODE_PC+=2;goto LOOP;//FE 72 00 80 64 10 0F////MOV_BIW  VB100,QB15
				case 0x8A:CODE_PC+=2;goto LOOP;//FE 8A 4C FE////DIAG_LED  254
				case 0x8B:CODE_PC+=2;goto LOOP;//FE 8B 0C 20 14////BGN_ITIME  MD20
				case 0x8C:CODE_PC+=2;goto LOOP;//FE 8C 00 8B B8 8B BC////CAL_ITIME  VD3000,VD3004 
				case 0x8E:CODE_PC+=2;goto LOOP;//FE 8E 4C 03////CLR_EVNT  3
				case 0x92:CODE_PC+=2;goto LOOP;//FE 92 0C 80 50////SET_RTCX  VB80 
				case 0x93:CODE_PC+=2;goto LOOP;//FE 93 0C 80 78////READ_RTCX  VB120 
								

				case 0x16://FE16//FOR(NEXT)
				{
					if(FOR_DEPTH<8)
					{
						if((FOR_NEXT_FLAG&(1<<FOR_DEPTH))==0)//本层FOR循环初次执行
						{
							if(ACC_BIT&MC_BIT&0x01)//如果接点接通
							{
								STEP1=PLC_PROG_NEW[(CODE_PC+1)];//
								if((STEP1>>16)==0)//初始值为变量
									STEP1=GET_U16_FROM(STEP1);
								else if((STEP1>>16)==0x44)//初始值为常数
									STEP1=STEP1&0xFFFF;
								STEP2=PLC_PROG_NEW[(CODE_PC+2)];//
								if((STEP2>>16)==0)//初始值为变量
									STEP2=GET_U16_FROM(STEP2);
								else if((STEP2>>16)==0x44)//初始值为常数
									STEP2=STEP2&0xFFFF;
								if(STEP1<=STEP2)//如果初始值不大于终止值
								{
									MOV_U16_TO(STEP1,(STEP0&0xFFFF));
									FOR_NEXT_FLAG |= 1<<FOR_DEPTH;
									NEXT_JIEDIAN_STACK[FOR_DEPTH]=JIE_DIAN;
									NEXT_STEP_STACK[FOR_DEPTH]=CODE_PC;
									FOR_DEPTH++;
									CODE_PC+=3;
									goto LOOP;
								}
								else//if(STEP1>STEP2)//如果初始值大于终止值
								{
							  //	FOR_NEXT_FLAG &= ~(1<<FOR_DEPTH);
									FOR_DEPTH++;
									CODE_PC+=3;
									goto NEXT_LOOP;//程序跳过，直到出现对应的NEXT指令
								}
							}
							else//if((ACC_BIT&0xMC_BIT&0x01)==0)//如果接点断开
							{
								FOR_NEXT_FLAG &= ~(1<<FOR_DEPTH);
								FOR_DEPTH++;
								CODE_PC+=3;
								goto NEXT_LOOP;//程序跳过，直到出现对应的NEXT指令
							}
						}
						else//if(FOR_NEXT_FLAG&(1<<FOR_DEPTH))//本层FOR循环执行在重复模式下
						{
							STEP1=GET_U16_FROM(STEP0&0xFFFF);
							STEP1++;
							STEP2=PLC_PROG_NEW[(CODE_PC+2)];//
							CODE_PC+=3;
							if((STEP2>>16)==0)//初始值为变量
								STEP2=GET_U16_FROM(STEP2&0xFFFF);
							else if((STEP2>>16)==0x44)//初始值为常数
								STEP2=STEP2&0xFFFF;
							if(STEP1>STEP2)//循环次数达到
							{
								FOR_NEXT_FLAG &= ~(1<<FOR_DEPTH);
								FOR_DEPTH++;
								goto NEXT_LOOP;//程序跳过，直到出现对应的NEXT指令
							}
							else//if(STEP1<=STEP2)//循环次数未达到
							{
								MOV_U16_TO(STEP1,(STEP0&0xFFFF));
								FOR_DEPTH++;
								goto LOOP;//程序顺序执行
							}
						}
					}
					else//if(FOR_DEPTH>=8)//FOR-NEXT嵌套超过8次
					{
					}
				}	
				
				
				default:return;
			}
		}
		default:return;
	}
STEP_LOOP://STEP步过程OFF跳过不执行
	PLCData.W.ENABLE.BYTE[(CODE_PC>>3)] |= 1<<(CODE_PC&0x07);
	STEP0=PLC_PROG_NEW[CODE_PC];
	switch(STEP0>>24)
	{
		case 0x00://LD BITnn
		case 0x01://LDN BITnn
		case 0x02://AND BITnn//A bit
		case 0x03://ANDN BITnn//AN bit
		case 0x04://OR BITnn//O bit
		case 0x05://ORN BITnn//ON  bit
		case 0x06://OUT BITnn//= bit
			
		case 0x07://LDI Im.n
		case 0x08://LDNI Im.n
		case 0x09://ANDI Im.n
		case 0x0A://ANDNI Im.n
		case 0x0B://ORI Im.n
		case 0x0C://ORNI Im.n
		case 0x0D://OUTI Qm.n
			
		case 0xA5://WDR//监视看门狗复位
			
		case 0xB1://INC_W
		case 0xB2://INC_DW
		case 0xB3://DEC_W			
		case 0xB4://DEC_DW
		case 0xBE://INV_W
		case 0xBF://INV_DW
		
		case 0xC3://C3 44 04 FF////HDEF  4  255
		case 0xC8://C8 0C 80 14////BCD_I  VW20
		case 0xC9://C9 0C 80 02////I_BCD  VW2
		case 0xCE://CE 44 03 09////ATCH  INT3  9
		case 0xCF://CF 4C FF////DTCH  255
		case 0xD1://D1 0C 80 C8////SET_RTC   VB200 
		case 0xD3:  //JMP LBLn//跳转至标号
		case 0xD4:	//LBLn//跳转目标标号
		case 0xD6:  //SBRn//子程序开始
		case 0xD5:	//CALL SBRn//呼叫子程序//CALL SBRn
		case 0xDB://DB 0C 80 64////READ_RTC  VB100
		case 0xDC://ALD//ANB//ANS
		case 0xDD://OLD//ORB//ORS				
		case 0xDE://LPS
		case 0xDF://LRD	
		case 0xE0://LPP
		case 0xE3://NOT//INV
		case 0xE8://NEXT(FOR_NEXT)//循环体结束
		case 0xEE://CEND条件结束
		case 0xEF://SWAP_W//高低字节交换		
		case 0xF0://NOP空指令
		case 0xF4://INV_B
		case 0xF5://INC_B
		case 0xF6://DEC_B
		{
			CODE_PC++;
   			goto STEP_LOOP;
		}
		case 0xE1://EU//三菱MEP//	松下DF
		case 0xE2://ED//三菱MEF//	松下DF/
		{
			JIE_DIAN++;
			CODE_PC++;
			goto STEP_LOOP;
		}
		case 0x90://LDW=
		case 0x91://LDB=
		case 0x92://ANDW=
		case 0x93://ANDB=
		case 0x94://ORW=
		case 0x95://ORB=
		case 0x96://LDW<=
		case 0x97://LDB<=
		case 0x98://LDW>=
		case 0x99://LDB>=
		case 0x9A://ANDW<=
		case 0x9B://ANDB<=
		case 0x9C://ANDW>=
		case 0x9D://ANDB>=
		case 0x9E://ORW<=
		case 0x9F://ORB<=
		case 0xA0://ORW>=
		case 0xA1://ORB>=
			
		case 0xA6://TON接通延时定时器
		case 0xA7://TONR有记忆接通延时定时器
		case 0xA8://CTU
		case 0xA9://CTUD
		
		case 0xAA://ADD_I
		case 0xAB://ADD_DI
		case 0xAC://SUB_I
		case 0xAD://SUB_DI
		case 0xAE://AE 00 80 04 80 06////MUL  VW4,VD6
		case 0xAF://AF 00 80 04 80 06////DIV  VW4,VD6
			
		case 0xB8://AND_W
		case 0xB9://AND_DW
		case 0xBA://OR_W
		case 0xBB://OR_DW
		case 0xBC://XOR_W
		case 0xBD://XOR_DW
			
		case 0xD0://D0 04 80 C8 03////NETR  VB200 3
		case 0xD2://D2 04 80 64 02////XMT  VB100 2 
		case 0xD7://D7 04 80 50 04////NETW  VB80 4 		
		case 0xD8://MOV_B
		case 0xD9://MOV_W
		case 0xDA://MOV_DW
			
		case 0xEB://EB 04 80 78 01////RCV  VB120 1 
			
		case 0xF1://AND_B
		case 0xF2://OR_B
		case 0xF3://XOR_B
		
		case 0xFA://FA 00 80 1E 80 64////AD_T_TBL  VW30,VW100
		case 0xFB://FB 00 80 0A 80 14////LIFO  VW10,VW20
		case 0xFC://FC 00 80 14 80 0A////FIFO  VW20,VW10
		{
			CODE_PC+=2;
   			goto STEP_LOOP;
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
			CODE_PC+=3;
   			goto STEP_LOOP;
		}
		
		
		
		case 0xCA://LSCR//装载SCR步//CA 30 01 
		{
			CODE_PC++;///////////////////////////////////////////////////
			goto STEP_LOOP;
		}
		case 0xCB://SCRT//SCR步转换//CB 30 01 
		{
			CODE_PC++;//
			goto STEP_LOOP;
		}
		case 0xCC://SCRE//SCR步结束//
		{
			CODE_PC++;
			goto LOOP;
		}
		
		
		case 0xE9://RET//子程序无条件返回
		case 0xEA://CRET//子程序条件返回
		{
			CODE_PC++;
			goto LOOP;
		}
		
		case 0xED:return;//END无条件结束
		
		
		case 0xF7://0xF7-AENO//指令完成ENO与操作//
		case 0xF8:
		case 0xF9:
		case 0xFD:
		
		
		case 0xFE:
		{
			switch((STEP0>>16)&0xFF)
			{
				case 0x0D://FE 0D 44 00 DE////PLS  222
				case 0x0E://FE 0E 44 09 FB////HSC  2555 
				{
					CODE_PC++;
					goto STEP_LOOP;
				}
				case 0x09://FE 09 00 80 0A 00 80 14////DECO  VB10  VW20 
				case 0x0A://FE 0A 00 80 14 00 80 0A////ENCO  VW20  VB10
				case 0x0F://TOF关断延时定时器	//FE0F
				case 0x10://CTD//FE10
				
				case 0x12://FE11-MUL_I//
				case 0x14://FE11-DIV_I//
				
				case 0x1F://FE1F-SET_BIT
				case 0x20://FE20-SETI_Q
				case 0x21://FE21-RST_BIT
				case 0x22://FE22-RSTI_Q
				
				case 0x25://FE25-ROR_B
				case 0x26://FE26-ROL_B
				case 0x27://FE27-SHR_B
				case 0x28://FE28-SHL_B
				case 0x29://FE29-ROR_W
				case 0x2A://FE2A-ROL_W
				case 0x2B://FE2B-ROR_DW
				case 0x2C://FE2C-ROL_DW
				case 0x2D://FE2D-SHR_W
				case 0x2E://FE2E-SHL_W
				case 0x2F://FE2F-SHR_DW
				case 0x30://FE30-SHL_DW
				case 0x31://FE 31 00 80 1E 00 80 1E////SEG   VB30  VB30 
				
				case 0x44://FE 44 04 80 5A 05////GET_ADDR  VB90 5 
				case 0x45://FE 45 04 80 3C 06////SET_ADDR  VB60 6 	
				case 0x46://LDB<>
				case 0x47://LDB<
				case 0x48://LDB>

				case 0x49://ANDB<>
				case 0x4A://ANDB<
				case 0x4B://ANDB>

				case 0x4C://ORB<>
				case 0x4D://ORB<
				case 0x4E://ORB>

				case 0x4F://LDW<>
				case 0x50://LDW<
				case 0x51://LDW>

				case 0x52://ANDW<>
				case 0x53://ANDW<
				case 0x54://ANDW>

				case 0x55://ORW<>
				case 0x56://ORW<
				case 0x57://ORW>
				
				
				case 0x6A://FE 6A 00 80 0A 80 14////B_I  VB10 VW20 
				case 0x6B://FE 6B 00 80 14 80 0A////I_B  VW20 VB10 
				case 0x6C://FE 6C 00 80 14 80 1E////I_DI  VW20 VD30 
				case 0x71://FE 71 00 00 0C 80 C8////MOV_BIR  IB12,VB200
				case 0x72://FE 72 00 80 64 10 0F////MOV_BIW  VB100,QB15
				case 0x8A://FE 8A 4C FE////DIAG_LED  254
				case 0x8B://FE 8B 0C 20 14////BGN_ITIME  MD20
				case 0x8C://FE 8C 00 8B B8 8B BC////CAL_ITIME  VD3000,VD3004 
				case 0x8E://FE 8E 4C 03////CLR_EVNT  3
				case 0x92://FE 92 0C 80 50////SET_RTCX  VB80 							
				case 0x93://FE 93 0C 80 78////READ_RTCX  VB120 
				{
					CODE_PC+=2;
					goto STEP_LOOP;
				}
				case 0x11://FE11-MUL_DI//
				case 0x13://FE11-DIV_DI//
				case 0x15:////FE 15 00 80 C8 00 80 1E 40 03////BLKMOV_D  VD200,VD30,3
				case 0x17:////FE 17 00 80 64 00 80 6E 40 03////BLKMOV_B  VB100,VB110,3
				case 0x18:////FE 18 00 80 64 00 80 78 40 06////BLKMOV_W  VW100,VW120,6	
				case 0x19://FE 19 00 80 0A 00 87 D0 40 17////FILL_N  VW10,VW2000,23
				case 0x1C://FE 1C 00 80 0A 00 80 C8 00 81 2C////TBL_FIND  VW10,VW200,VW300 
				case 0x32://FE32-ADD_R//
				case 0x33://FE32-SUB_R//
				case 0x34://FE32-MUL_R//
				case 0x35://FE32-DIV_R//
				case 0x36://FE 36 00 80 14 80 16////DI_R  VD20  VD22
				case 0x37://FE 37 00 80 06 80 08////TRUNC  VD6 VD8
				case 0x43://FE 43 00 80 02 80 04////ROUND  VD2 VD4	

				case 0x58://LDD<>
				case 0x59://LDD<
				case 0x5A://LDD>

				case 0x5B://ANDD<>
				case 0x5C://ANDD<
				case 0x5D://ANDD>

				case 0x5E://ORD<>
				case 0x5F://ORD<
				case 0x60://ORD>
						
				case 0x6D://FE 6D 00 80 1E 80 14////DI_I  VD30  VW20
				
				case 0x16://FE16//FOR(NEXT)
				{
					CODE_PC+=3;
					goto STEP_LOOP;
				}	
				
				
				default:return;
			}
		}
		default:return;
	}
NEXT_LOOP://FOR循环初值大于目标值时跳过不执行
	STEP0=PLC_PROG_NEW[CODE_PC];
	switch(STEP0>>24)
	{
		case 0x00://LD BITnn
		case 0x01://LDN BITnn
		case 0x02://AND BITnn//A bit
		case 0x03://ANDN BITnn//AN bit
		case 0x04://OR BITnn//O bit
		case 0x05://ORN BITnn//ON  bit
		case 0x06://OUT BITnn//= bit
			
		case 0x07://LDI Im.n
		case 0x08://LDNI Im.n
		case 0x09://ANDI Im.n
		case 0x0A://ANDNI Im.n
		case 0x0B://ORI Im.n
		case 0x0C://ORNI Im.n
		case 0x0D://OUTI Qm.n
			
		case 0xA5://WDR//监视看门狗复位
			
		case 0xB1://INC_W
		case 0xB2://INC_DW
		case 0xB3://DEC_W			
		case 0xB4://DEC_DW
		case 0xBE://INV_W
		case 0xBF://INV_DW

		case 0xC3://C3 44 04 FF////HDEF  4  255
		case 0xC8://C8 0C 80 14////BCD_I  VW20
		case 0xC9://C9 0C 80 02////I_BCD  VW2
		case 0xCE://CE 44 03 09////ATCH  INT3  9
		case 0xCF://CF 4C FF////DTCH  255				
		case 0xD1://D1 0C 80 C8////SET_RTC   VB200 			
		case 0xD3:  //JMP LBLn//跳转至标号
		case 0xD4:	//LBLn//跳转目标标号
		case 0xD6:  //SBRn//子程序开始
		case 0xD5:	//CALL SBRn//呼叫子程序//CALL SBRn
		case 0xDB://DB 0C 80 64////READ_RTC  VB100
		case 0xDC://ALD//ANB//ANS
		case 0xDD://OLD//ORB//ORS				
		case 0xDE://LPS
		case 0xDF://LRD	
		case 0xE0://LPP
		case 0xE3://NOT//INV
		case 0xEE://CEND条件结束
		case 0xEF://SWAP_W//高低字节交换		
		case 0xF0://NOP空指令
		case 0xF4://INV_B
		case 0xF5://INC_B
		case 0xF6://DEC_B
		{
			CODE_PC++;
   			goto NEXT_LOOP;
		}
		case 0xE1://EU//三菱MEP//	松下DF
		case 0xE2://ED//三菱MEF//	松下DF/
		{
			JIE_DIAN++;
			CODE_PC++;
			goto NEXT_LOOP;
		}
		case 0xE8://NEXT(FOR_NEXT)//循环体结束
		{
			CODE_PC++;
			FOR_DEPTH--;
			if((FOR_DEPTH==0)||(FOR_NEXT_FLAG&(1<<(FOR_DEPTH-1))))//最外层NEXT
			{
////			PLCData.W.ENABLE.BYTE[(CODE_PC>>3)] |= 1<<(CODE_PC&0x07);
				goto LOOP;
			}
			else//if(FOR_NEXT_FLAG&(1<<(FOR_DEPTH-1)))
				goto NEXT_LOOP;
		}
		case 0x90://LDW=
		case 0x91://LDB=
		case 0x92://ANDW=
		case 0x93://ANDB=
		case 0x94://ORW=
		case 0x95://ORB=
		case 0x96://LDW<=
		case 0x97://LDB<=
		case 0x98://LDW>=
		case 0x99://LDB>=
		case 0x9A://ANDW<=
		case 0x9B://ANDB<=
		case 0x9C://ANDW>=
		case 0x9D://ANDB>=
		case 0x9E://ORW<=
		case 0x9F://ORB<=
		case 0xA0://ORW>=
		case 0xA1://ORB>=
			
		case 0xA6://TON接通延时定时器
		case 0xA7://TONR有记忆接通延时定时器
		case 0xA8://CTU
		case 0xA9://CTUD
		
		case 0xAA://ADD_I
		case 0xAB://ADD_DI
		case 0xAC://SUB_I
		case 0xAD://SUB_DI
		case 0xAE://AE 00 80 04 80 06////MUL  VW4,VD6
		case 0xAF://AF 00 80 04 80 06////DIV  VW4,VD6
			
		case 0xB8://AND_W
		case 0xB9://AND_DW
		case 0xBA://OR_W
		case 0xBB://OR_DW
		case 0xBC://XOR_W
		case 0xBD://XOR_DW
		
		case 0xD0://D0 04 80 C8 03////NETR  VB200 3
		case 0xD2://D2 04 80 64 02////XMT  VB100 2 
		case 0xD7://D7 04 80 50 04////NETW  VB80 4 
		case 0xD8://MOV_B
		case 0xD9://MOV_W
		case 0xDA://MOV_DW
			
		case 0xEB://EB 04 80 78 01////RCV  VB120 1 
			
		case 0xF1://AND_B
		case 0xF2://OR_B
		case 0xF3://XOR_B
			
		case 0xFA://FA 00 80 1E 80 64////AD_T_TBL  VW30,VW100
		case 0xFB://FB 00 80 0A 80 14////LIFO  VW10,VW20
		case 0xFC://FC 00 80 14 80 0A////FIFO  VW20,VW10
		{
			CODE_PC+=2;
   			goto NEXT_LOOP;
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
			CODE_PC+=3;
   			goto NEXT_LOOP;
		}
		
		
		case 0xCA://LSCR//装载SCR步//CA 30 01 
		case 0xCB://SCRT//SCR步转换//CB 30 01 
		case 0xCC://SCRE//SCR步结束//
		{
			CODE_PC++;
			goto NEXT_LOOP;
		}
		
		
		case 0xE9://RET//子程序无条件返回
		case 0xEA://CRET//子程序条件返回
		{
			CODE_PC++;
			goto LOOP;
		}
		
		case 0xED:return;//END无条件结束
		
		
		case 0xF7://0xF7-AENO//指令完成ENO与操作//
		case 0xF8:
		case 0xF9:
		case 0xFD:
		
		
		case 0xFE:
		{
			switch((STEP0>>16)&0xFF)
			{
				case 0x0D://FE 0D 44 00 DE////PLS  222
				case 0x0E://FE 0E 44 09 FB////HSC  2555 
				{
					CODE_PC++;
					goto NEXT_LOOP;
				}
				case 0x09://FE 09 00 80 0A 00 80 14////DECO  VB10  VW20 
				case 0x0A://FE 0A 00 80 14 00 80 0A////ENCO  VW20  VB10
				case 0x0F://TOF关断延时定时器	//FE0F
				case 0x10://CTD//FE10
				
				case 0x12://FE11-MUL_I//
				case 0x14://FE11-DIV_I//
				
				case 0x1F://FE1F-SET_BIT
				case 0x20://FE20-SETI_Q
				case 0x21://FE21-RST_BIT
				case 0x22://FE22-RSTI_Q
				
				case 0x25://FE25-ROR_B
				case 0x26://FE26-ROL_B
				case 0x27://FE27-SHR_B
				case 0x28://FE28-SHL_B
				case 0x29://FE29-ROR_W
				case 0x2A://FE2A-ROL_W
				case 0x2B://FE2B-ROR_DW
				case 0x2C://FE2C-ROL_DW
				case 0x2D://FE2D-SHR_W
				case 0x2E://FE2E-SHL_W
				case 0x2F://FE2F-SHR_DW
				case 0x30://FE30-SHL_DW
				case 0x31://FE 31 00 80 1E 00 80 1E////SEG   VB30  VB30 
				
				case 0x44://FE 44 04 80 5A 05////GET_ADDR  VB90 5 
				case 0x45://FE 45 04 80 3C 06////SET_ADDR  VB60 6 	
				case 0x46://LDB<>
				case 0x47://LDB<
				case 0x48://LDB>

				case 0x49://ANDB<>
				case 0x4A://ANDB<
				case 0x4B://ANDB>

				case 0x4C://ORB<>
				case 0x4D://ORB<
				case 0x4E://ORB>

				case 0x4F://LDW<>
				case 0x50://LDW<
				case 0x51://LDW>

				case 0x52://ANDW<>
				case 0x53://ANDW<
				case 0x54://ANDW>

				case 0x55://ORW<>
				case 0x56://ORW<
				case 0x57://ORW>
				
				case 0x6A://FE 6A 00 80 0A 80 14////B_I  VB10 VW20 
				case 0x6B://FE 6B 00 80 14 80 0A////I_B  VW20 VB10 
				case 0x6C://FE 6C 00 80 14 80 1E////I_DI  VW20 VD30 
				case 0x71://FE 71 00 00 0C 80 C8////MOV_BIR  IB12,VB200
				case 0x72://FE 72 00 80 64 10 0F////MOV_BIW  VB100,QB15
				case 0x8A://FE 8A 4C FE////DIAG_LED  254
				case 0x8B://FE 8B 0C 20 14////BGN_ITIME  MD20
				case 0x8C://FE 8C 00 8B B8 8B BC////CAL_ITIME  VD3000,VD3004 
				case 0x8E://FE 8E 4C 03////CLR_EVNT  3
				case 0x92://FE 92 0C 80 50////SET_RTCX  VB80 
				case 0x93://FE 93 0C 80 78////READ_RTCX  VB120 
				{
					CODE_PC+=2;
					goto NEXT_LOOP;
				}
				case 0x11://FE11-MUL_DI//
				case 0x13://FE11-DIV_DI//
				case 0x15:////FE 15 00 80 C8 00 80 1E 40 03////BLKMOV_D  VD200,VD30,3
				case 0x17:////FE 17 00 80 64 00 80 6E 40 03////BLKMOV_B  VB100,VB110,3
				case 0x18:////FE 18 00 80 64 00 80 78 40 06////BLKMOV_W  VW100,VW120,6
				case 0x19://FE 19 00 80 0A 00 87 D0 40 17////FILL_N  VW10,VW2000,23
				case 0x1C://FE 1C 00 80 0A 00 80 C8 00 81 2C////TBL_FIND  VW10,VW200,VW300 
				case 0x32://FE32-ADD_R//
				case 0x33://FE32-SUB_R//
				case 0x34://FE32-MUL_R//
				case 0x35://FE32-DIV_R//
				case 0x36://FE 36 00 80 14 80 16////DI_R  VD20  VD22
				case 0x37://FE 37 00 80 06 80 08////TRUNC  VD6 VD8
				case 0x43://FE 43 00 80 02 80 04////ROUND  VD2 VD4	

				case 0x58://LDD<>
				case 0x59://LDD<
				case 0x5A://LDD>

				case 0x5B://ANDD<>
				case 0x5C://ANDD<
				case 0x5D://ANDD>

				case 0x5E://ORD<>
				case 0x5F://ORD<
				case 0x60://ORD>	
					
				case 0x6D://FE 6D 00 80 1E 80 14////DI_I  VD30  VW20
				{
					CODE_PC+=3;
					goto NEXT_LOOP;//程序跳过，直到出现对应的NEXT指令
				}	
				case 0x16://FE16//FOR(NEXT)
				{
					CODE_PC+=3;
					FOR_NEXT_FLAG &= ~(1<<FOR_DEPTH);
					FOR_DEPTH++;
					goto NEXT_LOOP;//程序跳过，直到出现对应的NEXT指令
				}	
				
				
				default:return;
			}
		}
		default:return;
	}
}




/*
0x//LD bit----------------0.32us
1x//LDN bit
2x//AND bit
3x//ANDN bit--------------0.32us
4x//OR bit----------------0.30us
5x//ORN bit
6x//OUT bit---------------0.39us


80//LD bit
81//LDN bit
82//AND bit
83//ANDN bit
84//OR bit
85//ORN bit
86//OUT bit


87//LDI Im.n
88//LDNI Im.n
89//ANDI Im.n
8A//ANDNI Im.n
8B//ORI Im.n
8C//ORNI Im.n
8D//OUTI Im.n




90//LDW=//90 00 F0 80 1F 40 F0 80 13 88         //LDW=
91//LDB=//91 04 80 64 64                        //LDB=
92//ANDW=//92 00 F0 80 1F 40 F0 80 13 88		//ANDW= 
93//ANDB=//93 04 80 64 64                       //ANDB=
94//ORW=//94 00 F0 80 1F 40 F0 80 13 88 		//ORW=
95//ORB=//95 04 80 64 64 						//ORB=
96//LDW<=//96 00 F0 80 1F 40 F0 80 13 88 		//LDW<=
97//LDB<=//97 00 F0 80 10 68 F0 80 10 72		//LDB<= 
98//LDW>=//98 00 F0 80 1F 40 F0 80 13 88 		//LDW>=
99//LDB>=//99 00 F0 80 1F 40 F0 80 13 88 		//LDB>=
9A//ANDW<=//9A 00 F0 80 1F 40 F0 80 13 88 		//ANDW<=
9B//ANDB<=//9B 00 F0 80 10 68 F0 80 10 72 		//ANDB<=
9C//ANDW>=//9C 00 F0 80 1F 40 F0 80 13 88 		//ANDW>=
9D//ANDB>=//9D 00 F0 80 1F 40 F0 80 13 88 		//ANDB>=
9E//ORW<=//9E 00 F0 80 1F 40 F0 80 13 88 		//ORW<=
9F//ORB<=//9F 00 F0 80 10 68 F0 80 10 72 		//ORB<=
A0//ORW>=//A0 00 F0 80 1F 40 F0 80 13 88 		//ORW>=
A1//ORB>=//A1 00 F0 80 1F 40 F0 80 13 88 		//ORB>=

A2//LDD=//A2 00 F0 80 1F 40 F0 80 13 88         //LDD=
A3//LDD<=//A3 00 F0 80 1F 40 F0 80 13 88 		//LDD<=
A4//LDD>=//A4 00 F0 80 1F 40 F0 80 13 88		//LDD>=
B5//ANDD=//B5 44 00 01 38 80 00 00 C3 50 		//ANDD=
B6//ANDD<=//B6 00 F0 80 1F 40 F0 80 13 88 		//ANDD<=
B7//ANDD>=//B7 00 F0 80 1F 40 F0 80 13 88 		//ANDD>=
C0//ORD=//C0 44 00 01 38 80 00 00 C3 50 		//ORD=
C1//ORD<=//C1 00 F0 80 1F 40 F0 80 13 88 		//ORD<=
C2//ORD>=//C2 00 F0 80 1F 40 F0 80 13 88 		//ORD>=




A5//WDR看门狗复位

A6//TON接通延时定时器//A6 44 00 28 00 64 //A6 40 00 3F 80 64 //A7 40 00 46 F0 80 27 10//
A7//TONR有记忆接通延时定时器
A8//CTU增计数器     //A8 44 00 0C 00 FC //A8 40 00 18 80 FC //A8 44 00 30 08 00  
A9//CTUD增减计数器	//A9 44 00 C8 27 FE
AA//ADD_I //AA 40 00 68 80 68 
AB//ADD_DI//AB 00 80 6C 80 68 
AC//SUB_I //AC 40 10 04 80 C8 
AD//SUB_DI//AD 40 00 00 10 04 80 C8 



B1//INC_W
B2//INC_DW
B3//DEC_W
B4//DEC_DW



B8//AND_W//B8 40 01 64 80 C8
B9//AND_DW//B9 00 80 C8 F0 80 10 04 
BA//OR_W//BA 00 80 C8 F0 80 10 04 
BB//OR_DW//BB 00 80 C8 F0 80 10 04 
BC//XOR_W//BC 40 00 C8 F0 80 10 04 
BD//XOR_DW//BD 40 00 00 00 22 80 C8

BE//INV_W
BF//INV_DW



CA//LSCR//装载SCR步//CA 30 01 
CB//SCRT//SCR步转换//CB 30 01 
CC//SCRE//SCR步结束//
CD//INT0//中断程序开始 中断程序入口//CD 00 01 
CE//ATCH//中断连接//
CF//DTCH//中断分离//


D3//JMP//D3 00 01//跳转
D4//LBL//D4 00 01//跳转标号 
D5//CALL SBRn//D5 00 01//调用子程序
D6//SBR0//子程序开始 子程序入口//D6 00 01 


D8//MOV_B//D8 00 80 64 F0 80 10 04 -----------------0.66us
D9//MOV_W//D9 00 80 64 F0 80 10 04 -----------------1.02us
DA//MOV_DW//DA 40 00 00 00 0C 80 C8-----------------1.21us 

DC//ANDLD	//三菱ANB//松下ANS 
DD//ORLD	//三菱ORB//松下ORS 
DE//LPS		//三菱PSH 
DF//LRD		//三菱PSRD 
E0//LPP		//三菱POP 
E1// EU		//三菱MEP//  松下DF 
E2// ED		//三菱MEF//  松下DF/ 
E3//NOT		//三菱INV 
E4//CRETI	//中断条件返回
E5//RETI	//中断程序返回
E6//DISI	//中断禁止
E7//ENI		//中断允许
E8//NEXT(FOR_NEXT)//循环体结束
E9//RET		//子程序返回
EA//CRET	//子程序条件返回


EC//STOP//停止//RUN转STOP模式
ED//END//结束
EE//CEND//有条件结束
EF 0C//SWAP//EF 0C 80 02 //EF 0C 20 09

F0//NOP//空操作指令//F0 FE

F1//AND_B//F1 00 80 64 80 C8// 
F2//OR_B //F2 00 80 C8 F0 80 10 04 
F3//XOR_B//F3 00 80 C8 F0 80 10 04 

F4//INV_B
F5//INC_B
F6//DEC_B

F7//AENO//指令完成ENO与操作//




FE0F//TOF关断延时定时器//FE 0F 44 00 29 01 2C //
FE10//CTD减计数器//FE 10 40 00 64 F0 80 27 FE 
FE11//MUL_DI  //FE 11 40 00 00 10 04 80 C8 
FE12//MUL_I   //FE 12 40 00 00 10 04 80 C8 
FE13//DIV_DI  //FE 13 40 10 04 80 C8 
FE14//DIV_I   //FE 14 40 10 04 80 CC 

FE16//FOR//(FOR_NEXT)//FE 16 00 20 0A 44 00 C8 00 30 1E 
FE 16    FOR  
00 20 0A MW10
44 00 C8 K200
00 30 1E SW30








FE1F//SET BIT//FE 1F 01 86 64 40 05 //FE 1F 01 88 C8 00 80 05 //FE 1F 01 FE 80 0F FF 00 8F FE //FE 1F 01 F6 80 10 05 00 F0 80 10 04 
FE20//SETI Qm.n//立即置位//FE 20 01 14 00 40 02 
FE21//RST BIT//FE 21 01 FE 80 1F 40 40 E1 
FE22//RSTI Qm.n//立即复位//FE 22 01 1C 00 40 02 

FE25//ROR_B
FE26//ROL_B
FE27//SHR_B
FE28//SHL_B
FE29//ROR_W
FE2A//ROL_W
FE2B//ROR_DW
FE2C//ROL_DW
FE2D//SHR_W
FE2E//SHL_W
FE2F//SHR_DW
FE30//SHL_DW

FE32//ADD_R//FE 32 70 42 D0 00 00 80 68 
FE33//SUB_R//FE 33 70 41 A0 00 00 80 C8 
FE34//MUL_R//FE 34 00 80 16 80 CC 
FE35//DIV_R//FE 35 70 42 0A 66 66 80 14


FE38//MOV_R//FE 38 70 43 48 66 66 80 14 







FE46//LDB<>//FE 46 40 C8 80 65						//LDB<> 
FE47//LDB<//FE 47 00 80 C8 F0 80 10 04				//LDB< 
FE48//LDB>//FE 48 00 F0 80 1F 40 F0 80 13 88        //LDB>

FE49//ANDB<>//FE 49 40 C8 80 65 					//ANDB<>
FE4A//ANDB<//FE 4A 00 80 C8 F0 80 10 04 			//ANDB<
FE4B//ANDB>//FE 4B 00 F0 80 1F 40 F0 80 13 88 		//ANDB>

FE4C//ORB<>//FE 4C 40 C8 80 65 						//ORB<>
FE4D//ORB<//FE 4D 00 80 C8 F0 80 10 04 				//ORB<
FE4E//ORB>//FE 4E 00 F0 80 1F 40 F0 80 13 88 		//ORB>


FE4F//LDW<>//FE 4F 00 F0 80 1F 40 F0 80 13 88 		//LDW<>
FE50//LDW<//FE 50 00 F0 80 1F 40 F0 80 13 88	 	//LDW<
FE51//LDW>//FE 51 00 F0 80 1F 40 F0 80 13 88 		//LDW>

FE52//ANDW<>//FE 52 00 F0 80 1F 40 F0 80 13 88	 	//ANDW<>
FE53//ANDW<//FE 53 00 F0 80 1F 40 F0 80 13 88 		//ANDW<
FE54//ANDW>//FE 54 00 F0 80 1F 40 F0 80 13 88	 	//ANDW>

FE55//ORW<>//FE 55 00 F0 80 1F 40 F0 80 13 88 		//ORW<>
FE56//ORW<//FE 56 00 F0 80 1F 40 F0 80 13 88 		//ORW<
FE57//ORW>//FE 57 00 F0 80 1F 40 F0 80 13 88 		//ORW>

FE58//LDD<>//FE 58 00 F0 80 1F 40 F0 80 13 88		//LDD<> 
FE59//LDD<//FE 59 00 F0 80 1F 40 F0 80 13 88 		//LDD<
FE5A//LDD>//FE 5A 00 F0 80 1F 40 F0 80 13 88	 	//LDD>

FE5B//ANDD<>//FE 5B 00 F0 80 1F 40 F0 80 13 88 		//ANDD<>
FE5C//ANDD<//FE 5C 00 F0 80 1F 40 F0 80 13 88	 	//AND<
FE5D//ANDD>//FE 5D 00 F0 80 1F 40 F0 80 13 88 		//ANDD>

FE5E//ORD<>//FE 5E 00 F0 80 1F 40 F0 80 13 88	 	//ORD<>
FE5F//ORD<//FE 5F 00 F0 80 1F 40 F0 80 13 88 		//ORD<
FE60//ORD>//FE 60 00 F0 80 1F 40 F0 80 13 88 		//ORD>




FE8E//CLR_EVNT//中断事件清除


0000FFFF-


87 04 01    		////LDI   I1.2 
8D 12 02    		////OUTI  Q2.1 


88 04 02    		////LDNI  I2.2// 
8B 06 03    		////ORI   I3.3//
8C 08 04    		////ORNI  I4.4// 
89 0A 05    		////ANDI  I5.5// 
8A 0E 0F    		////ANDNI I15.7// 
FE 20 01 1E 09 00 80 01    ////SETI  Q9.7 VB1// 
FE 22 01 1C 0F 00 20 05    ////RSTI  Q15.6 MB5// 


05 82    				////LD  M2.6// 
DB 0C 80 64   	 		////READ_RTC  VB100// 
D1 0C 80 C8   	 		////SET_RTC   VB200//
FE 93 0C 80 78 		   	////READ_RTCX  VB120// 
FE 92 0C 80 50 		   	////SET_RTCX  VB80// 


05 82    				////LD  M2.6// 
D2 04 80 64 02    		////XMT  VB100 2// 
EB 04 80 78 01    		////RCV  VB120 1// 
D0 04 80 C8 03    		////NETR  VB200 3//
D7 04 80 50 04    		////NETW  VB80 4// 
FE 44 04 80 5A 05    	////GET_ADDR  VB90 5// 
FE 45 04 80 3C 06    	////SET_ADDR  VB60 6// 


05 82    				////LD  M2.6 
FE 6A 00 80 0A 80 14    ////B_I  VB10 VW20// 
FE 6B 00 80 14 80 0A   	////I_B  VW20 VB10// 
FE 6C 00 80 14 80 1E   	////I_DI  VW20 VD30// 
FE 7C 00 80 14 00 80 C8 40 05   ////I_S VW20 VB200 5  
FE 6D 00 80 1E 80 14     ////DI_I  VD30  VW20//
FE 36 00 80 14 80 16     ////DI_R  VD20  VD22//
FE 7B 00 80 14 00 80 28 00 80 02////DI_S  VD20 VB40 VB2
D9 00 80 02 80 14    	////MOV_W  VW2 VW20// 
C8 0C 80 14     		////BCD_I  VW20//
D9 00 80 14 80 02       ////MOV_W  VW20 VW2//
C9 0C 80 02             ////I_BCD  VW2//
FE 43 00 80 02 80 04    ////ROUND  VD2 VD4//
FE 37 00 80 06 80 08    ////TRUNC  VD6 VD8//
FE 7A 00 80 20 00 80 64 00 80 02////R_S  VD32  VB100 VB2 
FE 6E 00 80 20 00 80 2D 40 05   ////ITA  VW32  VB45 5 
FE 6F 00 80 17 00 80 22 40 06   ////DTA  VD23  VB34 6
FE 70 00 80 0C 00 80 16 40 0C   ////RTA  VD12  VB22 12


05 82 							////LD  M2.6
FE 0B 00 80 20 00 80 20 40 16   ////ATH  VB32  VB32  22 
FE 0C 00 80 28 00 80 30 40 04	////HTA  VB40  VB48  4 
FE 88 03 00 81 80 64 02 81 03 01 01 80 C8////S_I  VB100  3  VW200   
FE 87 03 00 81 80 64 02 81 06 01 81 80 78////S_DI VB100  6  CD120   
FE 86 03 00 81 80 14 02 81 05 01 81 80 18////S_R  VB20   5  VD24 
FE 09 00 80 0A 00 80 14			////DECO  VB10  VW20// 
FE 0A 00 80 14 00 80 0A			////ENCO  VW20  VB10// 
FE 31 00 80 1E 00 80 1E         ////SEG   VB30  VB30// 


05 82 							////LD  M2.6 
C3 44 04 FF                     ////HDEF  4  255//
FE 0E 44 09 FB					////HSC  2555// 
FE 0D 44 00 DE                  ////PLS  222//
D9 00 80 02 80 08               ////MOV_W  VW2,VW8////
AE 00 80 04 80 06               ////MUL  VW4,VD6//
D9 00 80 02 80  08              ////MOV_W  VW2,VW8////
AF 00 80 04 80 06               ////DIV  VW4,VD6//
CE 44 03 09                     ////ATCH  INT3  9//
CF 4C FF                        ////DTCH  255//
FE 8E 4C 03                     ////CLR_EVNT  3//
FE 17 00 80 64 00 80 6E 40 03   ////BLKMOV_B  VB100,VB110,3
FE 18 00 80 64 00 80 78 40 06   ////BLKMOV_W  VW100,VW120,6
FE 15 00 80 C8 00 80 1E 40 03   ////BLKMOV_D  VD200,VD30,3
FE 71 00 00 0C 80 C8            ////MOV_BIR  IB12,VB200//
FE 72 00 80 64 10 0F            ////MOV_BIW  VB100,QB15//
FE 8A 4C FE                     ////DIAG_LED  254//
FE 07 01 24 02 01 86 1E 00 80 64////SHRB  M2.2,V30.3,VB100 


05 82 							////LD  M2.6 
FE 7F 02 00 81 80 64 00 81 80 C8////STR_LEN  VB100,VB200
FE 78 02 00 81 80 64 00 81 80 C8////STR_CPY  VB100,VB200 
FE 89 04 00 81 80 0A 00 81 80 14 00 81 83 E8 00 81 87 D0////SSTR_CPY  VB10,VB20,VB1000,VB2000 
FE 79 02 00 81 80 18 00 81 80 1A////STR_CAT  VB24,VB26
FE 7D 03 00 81 80 64 00 81 87 D0 00 81 80 02////STR_FIND  VB100,VB2000,VB2 
FE 7E 03 00 81 83 E8 00 81 87 D0 00 81 80 04////CHR_FIND  VB1000,VB2000,VB4 

05 82 							////LD  M2.6  
FB 00 80 0A 80 14               ////LIFO  VW10,VW20//
FC 00 80 14 80 0A               ////FIFO  VW20,VW10//
FA 00 80 1E 80 64               ////AD_T_TBL  VW30,VW100//
FE 19 00 80 0A 00 87 D0 40 17   ////FILL_N  VW10,VW2000,23
FE 1C 00 80 0A 00 80 C8 00 81 2C////TBL_FIND  VW10,VW200,VW300 

05 82 							////LD  M2.6  
FE 8B 0C 20 14 					////BGN_ITIME  MD20//
FE 8C 00 8B B8 8B BC            ////CAL_ITIME  VD3000,VD3004// 
F7                      		////AENO// 
FE 8C 00 8C 1C 8C 20            ////CAL_ITIME  VD3100,VD3104//   




*/


