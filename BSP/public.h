




#ifndef _PUBLIC_H_
#define _PUBLIC_H_

#include "stm32reg.h"
#include "system_stm32.h"
#include "plc_sfr.h"


#define IDProduct  			//1 IDProduct∆Ù”√–æ∆¨ID±£ª§  0 IDProductπÿ±’–æ∆¨ID±£ª§
#define LVTest    			//1∆Ù”√µÕ—πºÏ≤‚    			 0≤ª π”√µÕ—πºÏ≤‚
//#define S7_224XP


extern vu8  SM04_SM05;
extern vu8  PlcStatus;//PLC◊¥Ã¨:RUN or STOP or ERROR
extern vu8  PlcStatusLast;
extern vu8  PlcScanCount;//PLC…®√Ëº∆¥Œ
extern vu16  Cycle;
extern vu16  PlcMSec;
extern vu16  PlcScanTime;//PLC…®√Ë ±º‰
extern vu16  PpiTime;
extern vu8   PlcCommStatus;
extern vu8   PassWordFlag;
extern vu16  RunSwitchCycle;
extern vu16  StopSwitchCycle;


extern vu16 SendCount;//¥Æø⁄∑¢ÀÕ £”‡◊÷Ω⁄ ˝
extern vu16	SendRemain;//¥Æø⁄∑¢ÀÕƒø±Í◊÷Ω⁄ ˝
extern vu16	ReceiveCount;
extern vu16	ReceiveCountLast;
extern vu8 	CommFlag;//Õ®—∂±Í÷æ
/*COM_FLAG.0 ON∑¢ÀÕ◊¥Ã¨/OFFΩ” ’◊¥Ã¨
COM_FLAG.1   ◊÷∑˚¥Æ( ˝æ›øÏ)Ω” ’ÕÍ≥…±Í÷æ
COM_FLAG.2   ◊÷Ω⁄∑¢ÀÕÕÍ≥…±Í÷æ
*/
extern vu16 IAPCount;
extern vu32 IAPAddress;
////extern vu16  EndAddress;//END÷∏¡ÓÀ˘‘⁄µÿ÷∑∑(≤Ω∫≈)
extern vu16  MonitorStart;//º‡øÿ∆ ºµÿ÷∑
extern vu16  MonitorLength;//º‡øÿ≥§∂»
extern vu16  ProgramLength;//…œ¥´≥Ã–Ú≥§∂»
extern vu16  ProgramUploadCount;//“—…œ¥´≥Ã–Ú≥§∂»


extern vu8 	ReceiveBuffer[];//512byte ¥Æø⁄Ω” ’ª∫≥Â«¯
extern vu8 	ReceiveBufferLast[];//512byte ¥Æø⁄Ω” ’ª∫≥Â«¯
extern vu8  SendBuffer[];//¥Æø⁄∑¢ÀÕª∫≥Â«¯
extern vu8  IAPBuffer[];//≥Ã–Ú¥˙¬ÎIAP–¥»Îª∫≥Â«¯1024WORD//
extern vu16 FT_ON[];
extern vu16 FT_OFF[];
extern vu32 PLC_PROG_TEMP[]; 



extern const u8  PLC_PROG_DATA_SYS2_INIT[];
extern const u8  PLC_SYS1[];
extern const u8  PLC_SYS2[];
extern const u8  PLC_DATA[];
extern const u8  PLC_PROG_OLD[];
extern const u32 PLC_PROG_NEW[];
extern const u16 PLC_PROG_TABLE[];
extern const u8  PLC_EEPROM0[];//VB0~VB10239
extern const u8  PLC_EEPROM1[];//



extern void PLC_Init(void);//PLC ˝æ›≥ı ºªØ
extern void PLC_E2promSave(void);
extern void PLC_Run(void);
extern void PLC_Prog_Update(void);//”…PLC_PROG_OLD÷∏¡Ó±‡¬Î◊™ªªŒ™PLC_PROG_NEW
extern void PLC_Jiedian(void);//Ω”µ„–Ú∫≈∂‘”¶≤Ω∫≈  Ã¯◊™±Í∫≈°¢◊”≥Ã–Ú»Îø⁄≤Ω∫≈°¢Ω”µ„–Ú∫≈





#define PLC_BIT_ON(a)    PLCData.WORD[a>>4] |= (1<<(a&0x0F))      //Œª÷√ON
#define PLC_BIT_OFF(a)   PLCData.WORD[a>>4] &= ~(1<<(a&0x0F))   

#define PLC_BIT_TEST(a)  ((PLCData.WORD[a>>4]>>(a&0x0F))&0x01) // Œª≤‚ ‘//


#define BIT_CPL(a,x)     a=(a&(~(1<<x)))|(~a&(1<<x))//Œª»°∑¥
#define BIT_SET(a,x)     a=a|(1<<x)					//Œª÷√Œª
#define BIT_CLR(a,x)     a=a&(~(1<<x))				//Œª«Â¡„
#define BIT_TEST(a,x)    a&(1<<x)					//Œª≤‚ ‘



#define PLCData_ADDR   0x20000480
#define ChipIDL		*(vu32*)(0x1FFFF7E8)  
#define ChipIDM 	*(vu32*)(0x1FFFF7EC)  
#define ChipIDH 	*(vu32*)(0x1FFFF7F0) 


#define PLC_SYS1_ADDR  		0x8020000
#define PLC_SYS2_ADDR		0x8020800
#define PLC_DATA_ADDR		0x8021000
#define PLC_PROG_OLD_ADDR	0x8021800
#ifdef S7_224XP
	#define PLC_PROG_OLD_LENGTH  0x4000
	#define PLC_PROG_NEW_LENGTH  0x2000
	#define PLC_PROG_NEW_ADDR	0x8025800
	#define PLC_PROG_TABLE_ADDR 0x802D800
	#define PLC_EEPROM0_ADDR    0x8031800//
	#define PLC_EEPROM1_ADDR	0x8032000//VB0~VB10239
#else  //#ifdef S7_226
	#define PLC_PROG_OLD_LENGTH  0x6000
	#define PLC_PROG_NEW_LENGTH  0x3000
	#define PLC_PROG_NEW_ADDR	0x8027800
	#define PLC_PROG_TABLE_ADDR 0x8033800
	#define PLC_EEPROM0_ADDR    0x8037800//
	#define PLC_EEPROM1_ADDR	0x8038000//VB0~VB10239
#endif



#define  JIEDIAN_START  0x15A00


#define  TIM_BYTE  		0x0080
#define  CNT_BYTE  		0x00A0
#define  TIM_IN_BYTE  	0x2C60
#define  CTU_IN_BYTE  	0x2C80
#define  CTD_IN_BYTE  	0x2CA0
#define  CT_EN_BYTE  	0x2CC0

#define  TIM_BIT     (TIM_BYTE<<3)
#define  CNT_BIT     (CNT_BYTE<<3)
#define  TIM_IN_BIT  (TIM_IN_BYTE<<3)
#define  CTU_IN_BIT  (CTU_IN_BYTE<<3)
#define  CTD_IN_BIT  (CTD_IN_BYTE<<3)
#define  CT_EN_BIT   (CT_EN_BYTE<<3)




#define PLC_BYTE(a)     (*(vu8*)(u32)(PLCData_ADDR+a))
#define PLC_WORD(a)     (*(vu16*)(u32)(PLCData_ADDR+a))
#define PLC_DWORD(a)    (*(vu32*)(u32)(PLCData_ADDR+a))


typedef union
{
	vu8   BYTE[0x3F00];
	vu16  WORD[0x1F80];
	vu32  DWORD[0x0FC0];
	struct
	{
		union
		{
			vu8   BYTE[0x2C00];//512BYTE
			vu16  WORD[0x1600];//256WORD
			vu32  DWORD[0xB00];//128DWORD
			struct
			{
				vu8  I[0x20];		//0000-001F//0x0000-0x00FF// ‰»ÎºÃµÁ∆˜
				vu8  Q[0x20];		//0020-003F//0x0100-0x01FF// ‰≥ˆºÃµÁ∆˜
				vu8  M[0x20];		//0040-005F//0x0200-0x02FF//÷–º‰ºÃµÁ∆˜
				vu8  S[0x20];		//0060-007F//0x0300-0x03FF//◊¥Ã¨ºÃµÁ∆˜
				vu8  T[0x20];		//0080-009F//0x0400-0x04FF//∂® ±∆˜¥•µ„				
				vu8  C[0x20];		//00A0-00BF//0x0500-0x05FF//º∆ ˝∆˜¥•µ„
				vu8  SM[0x40];	    //00C0-00FF//0x0600-0x07FF//Ãÿ ‚÷–º‰ºÃµÁ∆˜//øÿ÷∆ºÃµÁ∆˜
				
				vu8  SM64[0x200];	//0100-02FF//0x0800-0x17FF//Ãÿ ‚÷–º‰ºÃµÁ∆˜//øÿ÷∆ºÃµÁ∆˜
				vu8  V[0x2800];     //0300-2AFF//0x1800-0x157FF//Õ®”√±‰¡ø
				vu8  L[0x40];	    //2B00-2B3F//0x15800-0x159FF//¡Ÿ ±±‰¡ø 
				vu8  PN[0xC0];      //2B40-2BFF//EU/ED±ﬂ—ÿ÷∏¡ÓΩ”µ„◊¥Ã¨±£¥Ê//¿€º∆ π”√¥Œ ˝0xC0*8=0x600=1536
			}BOOL;
		}BIT;//0000-2BFF
		vu32  S_LAST[0x08];		//2C00-2C1F//0x0300-0x03FF//◊¥Ã¨ºÃµÁ∆˜
		vu32  S_LAST_LAST[0x08];	//2C20-2C3F//0x0300-0x03FF//◊¥Ã¨ºÃµÁ∆˜
		vu8   TEMP[0x20];           //2C40-2C5F  
		vu8   TIM_IN[0x20];			//2C60-2C7F//∂® ±∆˜œﬂ»¶  
		vu8   CTU_IN[0x20];			//2C80-2C9F//º∆ ˝∆˜œﬂ»¶
		vu8   CTD_IN[0x20];			//2CA0-2CBF//º∆ ˝∆˜œﬂ»¶
		vu8   CT_EN[0x20];			//2CC0-2CDF//º∆ ˝∆˜º§ªÓ
		vu32  HCD[8];    			//2CE0-2CFF//∏ﬂÀŸº∆ ˝∆˜µ±«∞÷µ
		vu16  TCAP[0x100];   		//2D00-2EFF//∂® ±∆˜≤∂ªÒ’ﬂ
		vu16  TD[0x100];  			//2F00-30FF//∂® ±∆˜µ±«∞÷µ//1780//BC0
		vu16  CD[0x100];  			//3100-32FF//º∆ ˝∆˜µ±«∞÷µ
		vu16  AI[0x40];				//3300-337F//ƒ£ƒ‚¡ø ‰»Î             
		vu16  AQ[0x40];				//3380-33FF//ƒ£ƒ‚¡ø ‰≥ˆ
		vu16  LBL_STEP[0x100];      //3400-35FF////Ã¯◊™±Í∫≈∂‘”¶»Îø⁄≤Ω∫≈
		vu16  LBL_JIEDIAN[0x100];   //3600-37FF//
		vu16  SBR_STEP[0x40];       //3800-387F////◊”≥Ã–Ú±Í∫≈∂‘”¶»Îø⁄≤Ω∫≈
		vu16  SBR_JIEDIAN[0x40];    //3880-38FF//
		vu16  INT_STEP[0x80];       //3900-39FF////÷–∂œ±Í∫≈∂‘”¶»Îø⁄≤Ω∫≈
		vu16  INT_JIEDIAN[0x80];    //3A00-3AFF//
		union
		{
			vu8   BYTE[0x400];//1024BYTE
			vu16  WORD[0x200];//512WORD
			vu32  DWORD[0x100];//256DWORD
		}ENABLE;                    //3B00-3EFF
	}W;
}Type;
extern Type PLCData;

#endif




