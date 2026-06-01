


#ifndef ABOUT_PLC_RUN_H_
#define ABOUT_PLC_RUN_H_

#include "public.h"	
extern  vu16 GET_U16_FROM(vu16 k);
extern  vu32 GET_U32_FROM(vu16 k);
extern  void MOV_U16_TO(vu16 dat,vu16 k);
extern  void MOV_U32_TO(vu32 dat,vu16 k);



extern  void  TON(vu16 P,vu32 enable);//接通延时定时器
extern  void  TONR(vu16 P,vu32 enable);//有记忆接通延时定时器
extern  void  TOF(vu16 P,vu32 enable);//关断延时定时器
extern  void  CTU(vu16 P,vu32 enable);//增计数器
extern  void  CTD(vu16 P,vu32 enable);//减计数器
extern  void  CTUD(vu16 P,vu32 enable);//增减计数器





extern 	void  INV_B(vu32 k);//字节取反//F4
extern  void  INV_W(vu32 k);//字取反//BE
extern  void  INV_DW(vu32 k);//双字取反//BF

//extern void INC_B(vu32 k);//字节加一//F5
#define  INC_B(k)  PLCData.BYTE[k&0xFFFF]++	//字节加一	//F5
extern  void  INC_W(vu32 k);//字加一//B1
extern  void  INC_DW(vu32 k);//双字加一//B2

//extern void DEC_B(vu32 k);//字节减一//F6
#define  DEC_B(k)  PLCData.BYTE[k&0xFFFF]--	//字减一//F6
extern  void  DEC_W(vu32 k);//字减一//B3
extern  void  DEC_DW(vu32 k);//双字减一//B4




extern  void  MOV_B(vu16 P);//字节传送//D8
extern  void  MOV_W(vu16 P);//字传送//D9
extern  void  MOV_DW(vu16 P);//双字传送//DA




extern  void  SET_BIT(vu16 P);//位置1/ON  	//FE1F
extern  void  RST_BIT(vu16 P);//位置0/OFF   //FE21


extern  void  ROR_B(vu16 P);//字节循环右移	//FE25
extern  void  ROL_B(vu16 P);//字节循环左移  //FE26
extern  void  ROR_W(vu16 P);//字循环右移	//FE29
extern  void  ROL_W(vu16 P);//字循环左移	//FE2A
extern  void  ROR_DW(vu16 P);//双字循环右移	//FE2B
extern  void  ROL_DW(vu16 P);//双字循环左移	//FE2C

extern  void  SHR_B(vu16 P);//字节右移		//FE27
extern  void  SHL_B(vu16 P);//字节左移    	//FE28
extern  void  SHR_W(vu16 P);//字右移		//FE2D
extern  void  SHL_W(vu16 P);//字左移      	//FE2E
extern  void  SHR_DW(vu16 P);//双字右移 	//FE2F
extern  void  SHL_DW(vu16 P);//双字左移		//FE30




extern  void  ADD_I(vu16 P);//16位整数加法		//AA
extern  void  ADD_DI(vu16 P);//32位整数加法		//AB
extern  void  SUB_I(vu16 P);//16位整数减法		//AC
extern  void  SUB_DI(vu16 P);//32位整数减法		//AD
extern  void  MUL_I(vu16 P);//16位整数乘法      //FE12
extern  void  MUL_DI(vu16 P);//32位整数乘法		//FE11
extern  void  DIV_I(vu16 P);//16位整数除法		//FE14
extern  void  DIV_DI(vu16 P);//32位整数除法		//FE13

extern  void  ADD_R(vu16 P);//浮点数加法		//FE32
extern  void  SUB_R(vu16 P);//浮点数减法		//FE33
extern  void  MUL_R(vu16 P);//浮点数乘法		//FE34
extern  void  DIV_R(vu16 P);//浮点数除法		//FE35




extern  void  SWAP_W(vu32 k);//高低字节交换	//EF
//NOP										//F0

extern  void  AND_B(vu16 P);//字节与		//F1
extern  void  AND_W(vu16 P);//字与			//B8
extern  void  AND_DW(vu16 P);//双字与		//B9

extern  void  OR_B(vu16 P);//字节或			//F2
extern  void  OR_W(vu16 P);//字或			//BA
extern  void  OR_DW(vu16 P);//双字或		//BB

extern  void  XOR_B(vu16 P);//字节异或		//F3
extern  void  XOR_W(vu16 P);//字异或		//BC
extern  void  XOR_DW(vu16 P);//双字异或		//BD




extern  vu32  LD_W_E(vu16 P,vu32 enable);		//LDW=//0x90
extern  vu32  LD_B_E(vu16 P,vu32 enable);		//LDB=//0x91
extern  vu32  AND_W_E(vu16 P,vu32 enable);	//ANDW=//0x92
extern  vu32  AND_B_E(vu16 P,vu32 enable);	//ANDB=//0x93
extern  vu32  OR_W_E(vu16 P,vu32 enable);		//ORW=//0x94
extern  vu32  OR_B_E(vu16 P,vu32 enable);		//ORB=//0x95

extern  vu32  LD_W_LTE(vu16 P,vu32 enable);	//LDW<=//0x96
extern  vu32  LD_B_LTE(vu16 P,vu32 enable);	//LDB<=//0x97
extern  vu32  LD_W_GTE(vu16 P,vu32 enable);	//LDW>=//0x98
extern  vu32  LD_B_GTE(vu16 P,vu32 enable);	//LDB>=//0x99

extern  vu32  AND_W_LTE(vu16 P,vu32 enable);	//ANDW<=//0x9A
extern  vu32  AND_B_LTE(vu16 P,vu32 enable);	//ANDB<=//0x9B
extern  vu32  AND_W_GTE(vu16 P,vu32 enable);	//ANDW>=//0x9C
extern  vu32  AND_B_GTE(vu16 P,vu32 enable);	//ANDB>=//0x9D

extern  vu32  OR_W_LTE(vu16 P,vu32 enable);	//ORW<=//0x9E
extern  vu32  OR_B_LTE(vu16 P,vu32 enable);	//ORB<=//0x9F
extern  vu32  OR_W_GTE(vu16 P,vu32 enable);	//ORW>=//0xA0
extern  vu32  OR_B_GTE(vu16 P,vu32 enable);	//ORB>=//0xA1

extern  vu32  LD_D_E(vu16 P,vu32 enable);		//LDD=//0xA2
extern  vu32  LD_D_LTE(vu16 P,vu32 enable);	//LDD<=//0xA3
extern  vu32  LD_D_GTE(vu16 P,vu32 enable);	//LDD>=//0xA4

extern  vu32  AND_D_E(vu16 P,vu32 enable);	//ANDD=//0xB5
extern  vu32  AND_D_LTE(vu16 P,vu32 enable);	//ANDD<=//0xB6
extern  vu32  AND_D_GTE(vu16 P,vu32 enable);	//ANDD>=//0xB7

extern  vu32  OR_D_E(vu16 P,vu32 enable);		//ORD=//0xC0
extern  vu32  OR_D_LTE(vu16 P,vu32 enable);	//ORD<=//0xC1
extern  vu32  OR_D_GTE(vu16 P,vu32 enable);	//ORD>=//0xC2




extern  vu32  LD_B_NE(vu16 P,vu32 enable);	//LDB<>//0x46
extern  vu32  LD_B_LT(vu16 P,vu32 enable);	//LDB<//0x47
extern  vu32  LD_B_GT(vu16 P,vu32 enable);	//LDB>//0x48

extern  vu32  AND_B_NE(vu16 P,vu32 enable);	//ANDB<>//0x49
extern  vu32  AND_B_LT(vu16 P,vu32 enable);	//ANDB<//0x4A
extern  vu32  AND_B_GT(vu16 P,vu32 enable);	//ANDB>//0x4B

extern  vu32  OR_B_NE(vu16 P,vu32 enable);	//ORB<>//0x4C
extern  vu32  OR_B_LT(vu16 P,vu32 enable);	//ORB<//0x4D
extern  vu32  OR_B_GT(vu16 P,vu32 enable);	//ORB>//0x4E

extern  vu32  LD_W_NE(vu16 P,vu32 enable);	//LDW<>//0x4F
extern  vu32  LD_W_LT(vu16 P,vu32 enable);	//LDW<//0x50
extern  vu32  LD_W_GT(vu16 P,vu32 enable);	//LDW>//0x51

extern  vu32  AND_W_NE(vu16 P,vu32 enable);	//ANDW<>//0x52
extern  vu32  AND_W_LT(vu16 P,vu32 enable);	//ANDW<//0x53
extern  vu32  AND_W_GT(vu16 P,vu32 enable);	//ANDW>//0x54

extern  vu32  OR_W_NE(vu16 P,vu32 enable);	//ORW<>//0x55
extern  vu32  OR_W_LT(vu16 P,vu32 enable);	//ORW<//0x56
extern  vu32  OR_W_GT(vu16 P,vu32 enable);	//ORW>//0x57

extern  vu32  LD_D_NE(vu16 P,vu32 enable);	//LDD<>//0x58
extern  vu32  LD_D_LT(vu16 P,vu32 enable);	//LDD<//0x59
extern  vu32  LD_D_GT(vu16 P,vu32 enable);	//LDD>//0x5A

extern  vu32  AND_D_NE(vu16 P,vu32 enable);	//ANDD<>//0x5B
extern  vu32  AND_D_LT(vu16 P,vu32 enable);	//ANDD<//0x5C
extern  vu32  AND_D_GT(vu16 P,vu32 enable);	//ANDD>//0x5D

extern  vu32  OR_D_NE(vu16 P,vu32 enable);	//ORD<>//0x5E
extern  vu32  OR_D_LT(vu16 P,vu32 enable);	//ORD<//0x5F
extern  vu32  OR_D_GT(vu16 P,vu32 enable);	//ORD>//0x60








#endif


