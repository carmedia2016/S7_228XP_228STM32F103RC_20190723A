



#include "public.h"
#include "stm32flash.h"
#include "timer.h"
#include "port.h"
#include "uart.h"


vu8   SM04_SM05;
vu8   PlcStatus;
vu8   PlcStatusLast;
vu8   PlcScanCount;
vu16  PlcMSec;
vu16  PlcScanTime;
vu16  Cycle;
vu16  PpiTime;
vu8   PlcCommStatus;
vu8   PassWordFlag;
vu16  RunSwitchCycle;
vu16  StopSwitchCycle;

vu16  SendCount;//串口发送剩余字节数
vu16  SendRemain;//串口发送目标字节数
vu16  ReceiveCount;
vu16  ReceiveCountLast;
vu8   CommFlag;//通讯标志
/*COM_FLAG.0 ON发送状态/OFF接收状态
COM_FLAG.1   字符串(数据快)接收完成标志
COM_FLAG.2   字节发送完成标志
*/
vu16  IAPCount;
vu32  IAPAddress;
////vu16  EndAddress;//END指令所在地址(步号)
vu16  MonitorStart;//监控起始地址
vu16  MonitorLength;//监控长度
vu16  ProgramLength;//上传程序长度
vu16  ProgramUploadCount;//已上传程序长度


vu8   ReceiveBuffer[0x200];//512byte 串口接收缓冲区
vu8   ReceiveBufferLast[0x200];//512byte 串口接收缓冲区
vu8   SendBuffer[0x200];//串口发送缓冲区
vu8   IAPBuffer[0x0800];//程序代码IAP写入缓冲区1024WORD/2048BYTE//
vu16  FT_ON[0x20];
vu16  FT_OFF[0x20];
vu32  PLC_PROG_TEMP[0x208]; 




Type PLCData __attribute__((at(PLCData_ADDR)));//PLC软元件集合  结构体 //PLC数据区


const u8 PLC_PROG_DATA_SYS2_INIT[0x800]=
{
0x70,0x70,0x00,0x00,0x13,0x08,0x00,0x01,0x00,0x00,0x00,0x6D,0x00,0x00,0x00,0x00,//00
0x05,0x10,0x87,0xE8,0x31,0xEC,0x05,0x10,0x87,0xE6,0x31,0xEC,0x00,0x00,0x00,0x39,//10
0x00,0x00,0x00,0x10,0xFE,0x24,0x01,0x4A,0x82,0x64,0x09,0xED,0xD6,0x00,0x00,0xE9,//20
0xCD,0x00,0x00,0xE5,0x06,0x00,0x43,0x00,0x78,0x9C,0x63,0x67,0x60,0x64,0x60,0x86,//30
0x62,0x2E,0x01,0x06,0x26,0x06,0x10,0x60,0xBB,0xF6,0x7D,0xF3,0x99,0x0B,0x9F,0xB8,//40
0x45,0x19,0xA0,0x02,0x40,0xC0,0x1A,0xEC,0x14,0x14,0x6F,0xC0,0xC0,0xC0,0x23,0x04,//50
0x13,0x64,0xF5,0xF4,0x0B,0x01,0x89,0x00,0x00,0x13,0x30,0x08,0x7D,0x00,0x00,0x00,//60~6F

0x70,0x70,0x00,0x00,0x13,0x0A,0x00,0x01,0x00,0x00,0x00,0x3D,0x00,0x00,0x00,0x00,//70
0x02,0xFD,0xDB,0x71,0x31,0xEB,0x02,0xFD,0xDB,0x70,0x31,0xEB,0x00,0x00,0x00,0x19,//80
0x00,0x00,0x00,0x00,0x02,0x16,0x00,0x78,0x9C,0x63,0xE4,0xBC,0x7C,0x78,0xF7,0xF2,//90
0x6D,0x2B,0x2E,0x3D,0x35,0x64,0x40,0x00,0x00,0x66,0xBC,0x06,0x49,0x00,0x00,0x00,//A0~AF
	
0x70,0x70,0x00,0x00,0x13,0x0B,0x00,0x00,0x00,0x00,0x01,0x6A,0x00,0x00,0x00,0x00,//B0 
0x02,0xB0,0xF9,0xB4,0x31,0xEA,0x02,0xB0,0xF9,0xB2,0x31,0xEA,0x00,0x00,0x00,0x00,//C0
0x00,0x00,0x01,0x46,0x1C,0x03,0x20,0x00,0x01,0x01,0x01,0x00,0x1F,0x02,0x03,0x00,//D0
0x00,0x00,0x00,0x0A,0x00,0x0B,0x00,0x00,0x00,0x64,0x00,0x27,0x00,0x27,0x00,0x01,//E0
0x0E,0x06,0x00,0x00,0x10,0x02,0x28,0x00,0x00,0x01,0x84,0x00,0x00,0x00,0x0E,0x06,//F0
0x01,0x00,0x10,0x02,0x00,0x00,0x00,0x01,0x84,0x00,0x00,0x00,0x0E,0x06,0x02,0x00,//100
0x10,0x1F,0x00,0x20,0x00,0x00,0x1F,0x00,0x00,0x00,0x0E,0x06,0x03,0x00,0x10,0x1F,//110
0x00,0x20,0x00,0x00,0x1F,0x00,0x00,0x40,0x0E,0x06,0x04,0x00,0x10,0x1E,0x01,0x00,//120
0x00,0x00,0x1E,0x00,0x00,0x00,0x0E,0x06,0x05,0x00,0x10,0x02,0x00,0x12,0x00,0x00,//130
0x83,0x00,0x00,0x70,0x06,0x0E,0x66,0x66,0x00,0x66,0x0C,0x0F,0x2C,0x01,0xA7,0x8A,//140
0x2D,0x00,0xA7,0x8A,0x2D,0x00,0x04,0x02,0x0A,0x00,0x08,0x8E,0xFF,0xFC,0xFF,0xFF,//150
0x40,0x14,0x06,0x8F,0x00,0x00,0x00,0x00,0x1E,0x80,0x01,0x00,0x20,0x00,0x01,0x01,//160
0x01,0x00,0x1F,0x02,0x03,0x00,0x00,0x00,0x00,0x0A,0x00,0x0B,0x00,0x00,0x00,0x64,//170
0x00,0x27,0x00,0x27,0x00,0x01,0x48,0x90,0x10,0x02,0x00,0x01,0x00,0x00,0x81,0x00,//180
0x00,0x00,0x10,0x02,0x00,0x01,0x00,0x00,0x81,0x00,0x00,0x00,0x10,0x02,0x00,0x01,//190
0x00,0x00,0x81,0x00,0x00,0x00,0x10,0x02,0x00,0x01,0x00,0x00,0x81,0x00,0x00,0x00,//1A0
0x10,0x02,0x00,0x01,0x00,0x00,0x81,0x00,0x00,0x00,0x10,0x02,0x00,0x01,0x00,0x00,//1B0
0x81,0x00,0x00,0x00,0x10,0x02,0x00,0x01,0x00,0x00,0x81,0x00,0x00,0x00,0x44,0x91,//1C0
0x00,0x01,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,//1D0
0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,//1E0
0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,//1F0
0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,//200
0x00,0x00,0x04,0x92,0x00,0x00,0x04,0x93,0x01,0x00,0x00,0x00,0x00,0x00,0x00,0x00,//210~21F
};
const u8  PLC_SYS1[0x800] __attribute__((at(PLC_SYS1_ADDR)))=//PLC系统块//PLC配置区
{
#ifdef S7_224XP
	0x43,0x50,0x55,0x20,0x32,0x32,0x34,0x58,0x50,0x20,0x20,0x20,0x20,0x20,0x20,0x20,//00~0F//CPU-224XP-------
#else  //#ifdef S7_226
	0x43,0x50,0x55,0x20,0x32,0x32,0x36,0x20,0x20,0x20,0x20,0x20,0x20,0x20,0x20,0x20,//00~0F//CPU-226---------
#endif
	0x30,0x32,0x30,0x31,0x30,0x30,0x30,0x30,0x00,0x00,0x00,0x00,0x00,0x00,0xFF,0x00,//10~1F//0201            
	0x00,0x00,0x00,0x00,0xFF,0x00,0x00,0x00,0x00,0x00,0xFF,0x00,0x00,0x00,0x00,0x00,//20~2F
	0xFF,0x00,0x00,0x00,0x00,0x00,0xFF,0x00,0x00,0x00,0x00,0x00,0xFF,0x00,0x00,0x00,//30~3F
	0x00,0x00,0xFF,0x00,0x00,0x00,0x00,0x00,0xFF,0x00,0x00,0x00,0x00,0x00,0x00,0x01,//40~4F
	0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,//50~5F
	0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,//60~6F
	0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,//70~7F
	0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,//80~8F
	0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,//90~9F
	0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,//A0~AF
	0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x01,0x00,0x00,0x00,0x00,//B0~BF
	0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,//C0~CF
	0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,//D0~DF
	0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,//E0~EF
	0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,//F0~FF
	
	0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,//100~10F
	0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,//110~11F
	0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,//120~12F
	0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,//130~13F
	0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,//140~14F
	0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,//150~15F
	0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,//160~16F
	0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,//170~17F
	0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,//180~18F
	0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,//190~19F
	0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,//1A0~1AF
	0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,//1B0~1BF
	0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,//1C0~1CF
	0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,//1D0~1DF
	0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,//1E0~1EF
	0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,//1F0~1FF
	
	0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,//200~20F
	0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,//210~21F
	0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,//220~22F
	0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,//230~23F
	0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,//240~24F
	0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,//250~25F
	0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,//260~26F
	0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,//270~27F
	0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,//280~28F
	0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,//290~29F
	0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,//2A0~2AF
	0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,//2B0~2BF
	0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,//2C0~2CF
	0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,//2D0~2DF
	0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,//2E0~2EF
	0x00,0x00,0x00,0x00,0xFF,0xFF,0xFF,0xFF,0x67,0x45,0x23,0x01,0xEF,0xCD,0xAB,0x89,//2F0~2FF
	
	0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,//300~30F
	0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,//310~31F
	0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,//320~32F
	0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,//330~33F
	0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,//340~34F
	0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,//350~35F
	0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,//360~36F
	0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,//370~37F
	0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,//380~38F
	0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,//390~39F
	0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,//3A0~3AF
	0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,//3B0~3BF
	0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,//3C0~3CF
	0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,//3D0~3DF
	0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,//3E0~3EF
	0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,//3F0~3FF	
	
};

const u8  PLC_SYS2[0x800] __attribute__((at(PLC_SYS2_ADDR)))=//PLC系统块2//PLC配置区
{
0x70,0x70,0x00,0x00,0x13,0x0B,0x00,0x00,0x00,0x00,0x01,0x6A,0x00,0x00,0x00,0x00, 
0x02,0xB0,0xF9,0xB4,0x31,0xEA,0x02,0xB0,0xF9,0xB2,0x31,0xEA,0x00,0x00,0x00,0x00,
0x00,0x00,0x01,0x46,0x1C,0x03,0x20,0x00,0x01,0x01,0x01,0x00,0x1F,0x02,0x03,0x00,
0x00,0x00,0x00,0x0A,0x00,0x0B,0x00,0x00,0x00,0x64,0x00,0x27,0x00,0x27,0x00,0x01,
0x0E,0x06,0x00,0x00,0x10,0x02,0x28,0x00,0x00,0x01,0x84,0x00,0x00,0x00,0x0E,0x06,
0x01,0x00,0x10,0x02,0x00,0x00,0x00,0x01,0x84,0x00,0x00,0x00,0x0E,0x06,0x02,0x00,
0x10,0x1F,0x00,0x20,0x00,0x00,0x1F,0x00,0x00,0x00,0x0E,0x06,0x03,0x00,0x10,0x1F,
0x00,0x20,0x00,0x00,0x1F,0x00,0x00,0x40,0x0E,0x06,0x04,0x00,0x10,0x1E,0x01,0x00,
0x00,0x00,0x1E,0x00,0x00,0x00,0x0E,0x06,0x05,0x00,0x10,0x02,0x00,0x12,0x00,0x00,
0x83,0x00,0x00,0x70,0x06,0x0E,0x66,0x66,0x00,0x66,0x0C,0x0F,0x2C,0x01,0xA7,0x8A,//
0x2D,0x00,0xA7,0x8A,0x2D,0x00,0x04,0x02,0x0A,0x00,0x08,0x8E,0xFF,0xFC,0xFF,0xFF,
0x40,0x14,0x06,0x8F,0x00,0x00,0x00,0x00,0x1E,0x80,0x01,0x00,0x20,0x00,0x01,0x01,
0x01,0x00,0x1F,0x02,0x03,0x00,0x00,0x00,0x00,0x0A,0x00,0x0B,0x00,0x00,0x00,0x64,
0x00,0x27,0x00,0x27,0x00,0x01,0x48,0x90,0x10,0x02,0x00,0x01,0x00,0x00,0x81,0x00,
0x00,0x00,0x10,0x02,0x00,0x01,0x00,0x00,0x81,0x00,0x00,0x00,0x10,0x02,0x00,0x01,
0x00,0x00,0x81,0x00,0x00,0x00,0x10,0x02,0x00,0x01,0x00,0x00,0x81,0x00,0x00,0x00,
0x10,0x02,0x00,0x01,0x00,0x00,0x81,0x00,0x00,0x00,0x10,0x02,0x00,0x01,0x00,0x00,
0x81,0x00,0x00,0x00,0x10,0x02,0x00,0x01,0x00,0x00,0x81,0x00,0x00,0x00,0x44,0x91,
0x00,0x01,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
0x00,0x00,0x04,0x92,0x00,0x00,0x04,0x93,0x01,0x00,	
};
const u8  PLC_DATA[0x800] __attribute__((at(PLC_DATA_ADDR)));//PLC系统块2//PLC配置区


//PLC程序块//PLC用户程序代码
//由上位机编程软件下载而来的PLC用户程序代码，并不直接执行解释，执行前转换为PLC_PROG_NEW新代码
const u8  PLC_PROG_OLD[PLC_PROG_OLD_LENGTH] __attribute__((at(PLC_PROG_OLD_ADDR)))=
{

	0x70,0x70,0x00,0x00,0x13,0x08,0x00,0x01,0x00,0x00,0x00,0xC5,0x00,0x00,0x00,0x00,
	0x02,0x5D,0x72,0xFE,0x31,0xE2,0x04,0x3D,0xDF,0x35,0x31,0xE1,0x00,0x00,0x00,0x44,
	0x00,0x00,0x00,0x5D,0xFE,0x24,0x01,0x4A,0x82,0x64,0x09, 
  //70 70 00 00 13 08 00 01 00 00 00 C3 00 00 00 00 
  //00 15 9D AE 31 E2 04 3D DF 35 31 E1 00 00 00 42 
  //00 00 00 5D
	0X00,0X00,//LD I0.0
	0X62,0X00,//=  Q0.0
	
	0X00,0X40,//LD    I0.1
	0X42,0X40,//O     Q0.1
	0X30,0X80,//AN    I0.2
	0X62,0X40,//=     Q0.1
	
	0X00,0XC0,//LD  I0.3  //
	0XE2,//ED
	0X86, 0X80, 0X64,//OUT V100.0
	0XF5,0X0C,0X80,0X00,//INC_B VB0
	0X01,0X00,//LD  I0.4
	0XE2,//ED
	0X86, 0X82, 0X64,//OUT V100.1
	0XB1,0X0C,0X80,0X02,//INC_W VW2
	
	0X80, 0X80, 0X64,//LD  V100.0
	0X42,0XC0,//OR  Q0.3
	0X83, 0X82, 0X64,//ANDN V100.1
	0X62,0XC0,//OUT  Q0.3
	
	0X08,0X40,//LD SM0.1
	0XD9,0X40,0XAA,0X55,0X80,0X68, //MOV_W 16#AA55,VW104
	0X01,0X40,//LD I0.5
	0XE2,//ED
	0XEF,0X0C,0X80,0X68, //SWAP VW104
	
	0X08,0X00,//LD SM0.0
	0XD8,0X00,0X80,0X68,0X80,0X66, //MOV_B VB104,VB102
	0XD9,0X00,0X80,0X68,0X80,0X6A, //MOV_W VW104,VW106
	0XDA,0X00,0X80,0X68,0X80,0X70, //MOV_D VD104,VD112
	
	
	0xED,
};

//由源代码PLC_PROG_OLD转换而来的用于直接执行解释的PLC用户程序代码
const u32  PLC_PROG_NEW[PLC_PROG_NEW_LENGTH] __attribute__((at(PLC_PROG_NEW_ADDR)))=
{
	0x00000000,
	0x06000100,
	
	0x00000001,
	0x04000101,
	0x03000002,
	0x06000101,
	
	0x00000003,
	0xE2000000,
	0x06001B20,
	0xF50C0300,
	
	0x00000004,
	0xE2000000,
	0x06001B21,
	0xB10C0302,
	
	0x00001B20,
	0x04000103,
	0x03001B21,
	0x06000103,
	
	0x00000601,
	0xD9400368,
	0x000055AA,
	
	0x00000005,
	0xE2000000,
	0xEF0C0368,
	
	0x00000600,
	0xD8000366,
	0x00000368,
	0xD900036A,
	0x00000368,
	0xDA000370,
	0x00000368,
	

	
	
	0xED000000,
	0xFFFFFFFF,
	0xFFFFFFFF,
	0xFFFFFFFF,
	0xFFFFFFFF,
	0xFFFFFFFF,
	
};






const u16  PLC_PROG_TABLE[0x2000] __attribute__((at(PLC_PROG_TABLE_ADDR)));
const u8   PLC_EEPROM0[0x800]   __attribute__((at(PLC_EEPROM0_ADDR)));//
const u8   PLC_EEPROM1[0x2800]  __attribute__((at(PLC_EEPROM1_ADDR)));//VB0~VB10239



void PLC_E2promSave(void)
{
	u16 i;
	u16 k;
	vu16 m;
	vu32 addr;
	for(m=300;m>0;m--)
	{
		if(GPIOB_IDR&(1<<3))
		{
			MyDelay(10,us);
			if(m<2)
			{
				RCC_AHBENR=0;
				RCC_APB1ENR=0;
				RCC_APB2ENR=0;//关闭所有外设，准备在写FLASH保持数据后停机				
		
				for(k=0x0BC0,i=0;i<0x100;i++,k++)
					PLC_PROG_TEMP[i]=PLCData.DWORD[k];//TD0~TD255 CD0~CD255
				for(k=0x10,i=0x100;i<0x108;i++,k++)
					PLC_PROG_TEMP[i]=PLCData.DWORD[k];//MB0~MB31
				STM32FLASH_Write((u32)PLC_EEPROM0,(u16*)PLC_PROG_TEMP,0x210);	

				addr=(u32)PLC_EEPROM1;
				for(k=0xC0,i=0;i<0x200;i++,k++)
					PLC_PROG_TEMP[i]=PLCData.W.BIT.DWORD[k];//VB0~VB2047
				STM32FLASH_Write(addr,(u16*)PLC_PROG_TEMP,0x400);
				addr+=0x800;
				
				for(i=0;i<0x200;i++,k++)
					PLC_PROG_TEMP[i]=PLCData.W.BIT.DWORD[k];//VB2048~VB4095
				STM32FLASH_Write(addr,(u16*)PLC_PROG_TEMP,0x400);
				addr+=0x800;
				
				for(i=0;i<0x200;i++,k++)
					PLC_PROG_TEMP[i]=PLCData.W.BIT.DWORD[k];//VB4096~VB6143
				STM32FLASH_Write(addr,(u16*)PLC_PROG_TEMP,0x400);
				addr+=0x800;
				
				for(i=0;i<0x200;i++,k++)
					PLC_PROG_TEMP[i]=PLCData.W.BIT.DWORD[k];//VB6144~VB8191
				STM32FLASH_Write(addr,(u16*)PLC_PROG_TEMP,0x400);
				addr+=0x800;
				
				for(i=0;i<0x200;i++,k++)
					PLC_PROG_TEMP[i]=PLCData.W.BIT.DWORD[k];//VB8192~VB10239
				STM32FLASH_Write(addr,(u16*)PLC_PROG_TEMP,0x400);
				
				while(1);//数据保存完毕，进入死循环停机
			}
		}
		else//if((GPIOB_IDR&(1<<3))==0)
			break;
	}
}
void PLC_E2promRead(void)
{
	u16 k;
	u16 start;
	u16 length;
	for(k=0;k<0xFC0;k++)
		PLCData.DWORD[k]=0;
	
	for(k=0x40;k<0x94;k+=0x0E)
	{
		start=(PLC_SYS2[k+0x0C]<<5)+(PLC_SYS2[k+0x0D]>>3);////start=((PLC_SYS2[k+0x0C]<<8)+PLC_SYS2[k+0x0D])>>3;
		length=(PLC_SYS2[k+0x06]<<8)+PLC_SYS2[k+0x07];
		switch(PLC_SYS2[k+0x0A])
		{
			case 0x84://V变量
			{
				if(start<0x2800)//起始在有效范围
				{
					if((start+length)>0x2800)//结束限制在有效范围
						length=0x2800-start;
					while(length--)
					{
						PLCData.W.BIT.BOOL.V[start]=PLC_EEPROM1[start];
						start++;
					}
				}
				break;
			}
			case 0x83://M中间继电器
			{
				if(start<0x20)//起始在有效范围
				{
					if((start+length)>0x20)//结束限制在有效范围
						length=0x20-start;
					while(length--)
					{
						PLCData.W.BIT.BOOL.M[start]=PLC_EEPROM0[start+0x400];
						start++;
					}
				}
				break;
			}
			case 0x1E://C计数器
			{
				if(start<0x100)//起始在有效范围
				{
					if((start+length)>0x100)//结束限制在有效范围
						length=0x100-start;
					while(length--)
					{
						PLCData.W.CD[start]=PLC_EEPROM0[(start<<1)+0x200]+(PLC_EEPROM0[(start<<1)+0x201]<<8);
						start++;
					}
				}
				break;
			}
			case 0x1F://T定时器
			{
				if(start<0x20)//起始在有效范围
				{
					if((start+length)>0x20)//结束限制在有效范围
						length=0x20-start;
					while(length--)
					{
						PLCData.W.TD[start]=PLC_EEPROM0[(start<<1)]+(PLC_EEPROM0[(start<<1)+0x01]<<8);
						start++;
					}
				}
				else if((start>=0x40)&&(start<0x60))//起始在有效范围
				{
					if((start+length)>0x60)//结束限制在有效范围
						length=0x60-start;
					while(length--)
					{
						PLCData.W.TD[start]=PLC_EEPROM0[(start<<1)]+(PLC_EEPROM0[(start<<1)+0x01]<<8);
						start++;
					}
				}
				break;
			}
		}
	}
}
void PLC_DataClear(void)
{

}


void PLC_Init(void)
{
	u16 i;
	u32 shu[3];
	u32 temp0=ChipIDL;
	u32 temp1=ChipIDM;
	u32 temp2=ChipIDH;
	
	PLC_E2promRead();
//	PLC_DataClear();
	
	for(i=0;i<0x0C;i+=4)
		shu[(i>>2)]=PLC_SYS1[0x2F4+i]+(PLC_SYS1[0x2F5+i]<<8)+(PLC_SYS1[0x2F6+i]<<16)+(PLC_SYS1[0x2F7+i]<<24);
	if((shu[0]==0xFFFFFFFF)&&(shu[1]==0x01234567)&&(shu[2]==0x89ABCDEF))
	{
		for(i=0;i<0x2F4;i++)
			IAPBuffer[i]=PLC_SYS1[i];
		for(i=0x300;i<0x400;i++)
			IAPBuffer[i]=PLC_SYS1[i];
		IAPBuffer[0x2F4]=temp0&0xFF;
		IAPBuffer[0x2F5]=(temp0>>8)&0xFF;
		IAPBuffer[0x2F6]=(temp0>>16)&0xFF;
		IAPBuffer[0x2F7]=temp0>>24;
		
		IAPBuffer[0x2F8]=temp1&0xFF;		//67
		IAPBuffer[0x2F9]=(temp1>>8)&0xFF;	//45
		IAPBuffer[0x2FA]=(temp1>>16)&0xFF;	//23
		IAPBuffer[0x2FB]=temp1>>24;			//01
		
		IAPBuffer[0x2FC]=temp2&0xFF;		//EF
		IAPBuffer[0x2FD]=(temp2>>8)&0xFF;	//CD
		IAPBuffer[0x2FE]=(temp2>>16)&0xFF;	//AB
		IAPBuffer[0x2FF]=temp2>>24;			//89
		
		STM32FLASH_Write((u32)PLC_SYS1,(u16*)IAPBuffer,0x200);
	}
#ifdef IDProduct	
	for(i=0;i<0x0C;i+=4)
		shu[(i>>2)]=PLC_SYS1[0x2F4+i]+(PLC_SYS1[0x2F5+i]<<8)+(PLC_SYS1[0x2F6+i]<<16)+(PLC_SYS1[0x2F7+i]<<24);
	if((temp0==shu[0])&&(temp1==shu[1])&&(temp2==shu[2]))
#endif
	{
		PORT_Init();//端口初始化
		TIM2_Init();//配置并启动定时器2
		USART1_Init();//UART1设置
			
		PLC_Prog_Update();//程序代码转换///////////////////////////////////////
		PLC_Jiedian();//接点序号对应步号  跳转标号、子程序入口步号、接点序号
		
		SM04_SM05=0;
		PlcMSec=0;
		PlcScanTime=0;
		PlcStatus=1;
		PlcStatusLast=0;
		PlcScanCount=0;
		Cycle=0;
		PLC_BYTE(SM0)=0x03;//SM0.0=1//SM0.1=1
		PassWordFlag=0;
		RunSwitchCycle=0;
		StopSwitchCycle=0;
	}
}


//返回位地址，最高字节(bit24~bit31)为源代码占用长度
u32 BIT_ADDR_BY(u16 k)
{
	u16 temp1;
	u16 temp2=0;
	u16 temp3; 
	u16 temp4; 
	u32 temp5=0; 
	temp1 = PLC_PROG_OLD[k];
	temp2 = PLC_PROG_OLD[k+1];
	if((temp1>>4)==0x0F)
	{
		temp3 = PLC_PROG_OLD[k+2];
		temp4 = PLC_PROG_OLD[k+3];
	//	if((temp2>>4)==4)
	//		temp6=0x0600;
	//	else if((temp2>>4)==8)
	//		temp6=0x1800;
		switch(temp2>>4)
		{
			case 4:   temp5=0x0600;break;//SM特殊中间继电器
			case 8:   temp5=0x1800;break;//V通用用户变量
		}
		temp5 += (4<<24) + (temp3<<11) + (temp4<<3) + ((temp1&0x0F)>>1);
		//       字节长度  位元件基址    高字节     低字节        位偏移
	}
	else//if((temp1>>4)!=0x0F)
	{
		switch(temp1>>4)
		{
			case 0:		//Im.n
			case 1:		//Qm.n
			case 2:		//Mm.n
			case 3:		temp5=temp1>>4;		break;//Sm.n
			
			case 4:   	temp5=0x06;		break;//SM特殊中间继电器
			case 5:		temp5=0x04;		break;//Tn
			case 6:		temp5=0x05;		break;//Cn
			
			case 8:   	temp5=0x18;		break;//V通用用户变量
			case 0x0E:	temp5=0x158		;break;//L临时变量
		}
		temp5 = (2<<24) + (temp5<<8) + (temp2<<3) + ((temp1&0x0F)>>1) + ((temp1&0x01)<<11);
		//		字节长度  位元件基址   低字节        位偏移             256字节区域外         
	}
	return temp5;
}

//返回字节地址，最高字节(bit24~bit31)为源代码占用长度
u32 BYTE_ADDR_BY(u16 k)
{
	u16 temp0; 
	u16 temp1;
	u16 temp2=0;
	u16 temp3; 
//	u16 temp4; 
	u32 temp5=0; 
	temp0 = PLC_PROG_OLD[k];
	temp1 = PLC_PROG_OLD[k+1];
	if(temp0==0xF0)
	{
		if(temp1==0x80)//VB4096~
		{
			temp2 = PLC_PROG_OLD[k+2];
			temp3 = PLC_PROG_OLD[k+3];
			temp5 = (4<<24) + 0x300 + (temp2<<8) + temp3;
		//	结果   占用字节数  基址    高8位       低8位
		}
	}
	else//if(temp0!=0xF0)
	{
		switch(temp0>>4)
		{
			case 0:		temp5=0;		break;//IBn
			case 1:		temp5=0x20;		break;//QBn
			case 2:		temp5=0x40;		break;//MBn
			case 3:		temp5=0x60;		break;//SBn
			case 4:		temp5=0xC0;		break;//SMBn
			case 5:		temp5=0x80;		break;//SBn
			case 6:		temp5=0xA0;		break;//SBn
			case 8:		temp5=0x300;	break;//VBn
			case 0x0E:	temp5=0x2B00;	break;//LBn
		}
		temp5 = (2<<24) + temp5 + ((temp0&0x0F)<<8) + temp1;
	//	结果   占用字节数  基址    高8位              低8位
	}
	return temp5;
}

void PLC_Jiedian(void)//接点序号与对应步号建立关系
{
	vu16 JIE_DIAN=0;
	vu16 temp1=0;
	vu32 STEP0=0;
	do{
		STEP0=PLC_PROG_NEW[temp1];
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
			
			case 0xA5://0xA5-WOR//监视看门狗复位
	
			case 0xB1://INC_W
			case 0xB2://INC_DW
			case 0xB3://DEC_W			
			case 0xB4://DEC_DW
				
			case 0xBE://INV_W
			case 0xBF://INV_DW
						
			
			case 0xC3://C3 44 04 FF////HDEF  4  255
					
			case 0xC8://C8 0C 80 14////BCD_I  VW20
			case 0xC9://C9 0C 80 02////I_BCD  VW2
			case 0xCA://LSCR//装载SCR步//CA 30 01 
			case 0xCB://SCRT//SCR步转换//CB 30 01 
			case 0xCC://0xCC-SCRE//SCR步结束//
				
			case 0xCE://CE 44 03 09////ATCH  INT3  9
			case 0xCF://CF 4C FF////DTCH  255
				
			case 0xD1://D1 0C 80 C8////SET_RTC   VB200 
			case 0xD3://JMP跳转
			case 0xD5://CALL呼叫子程序
				
			case 0xDB://DB 0C 80 64////READ_RTC  VB100 
			case 0xDC://ALD//ANB//ANS
			case 0xDD://OLD//ORB//ORS				
			case 0xDE://LPS
			case 0xDF://LRD	
			case 0xE0://LPP
			
			case 0xE3://NOT//INV
				
			case 0xE4://CRETI	//中断条件返回
			case 0xE5://RETI	//中断程序返回
			case 0xE6://DISI	//中断禁止
			case 0xE7://ENI		//中断允许
			case 0xE8://NEXT(FOR_NEXT)//循环体结束
			case 0xE9://RET		//子程序返回
			case 0xEA://CRET	//子程序条件返回
			case 0xEC://0xEC-STOP//RUN-->STOP模式转换
			case 0xED://END
			case 0xEE://CEND
			case 0xEF://SWAP_W//高低字节交换	
			case 0xF0://NOP
			
			case 0xF4://INV_B
			case 0xF5://INC_B
			case 0xF6://DEC_B
			
			case 0xF7://0xF7-AENO//指令完成ENO与操作//
			{
				temp1++;break;
			}
				
			case 0xCD://INT_n中断程序入口
			{
				temp1++;break;
			}
			case 0xD4://LBL跳转标号开始
			{
				temp1++;
				PLCData.W.LBL_STEP[STEP0&0xFF]=temp1;
				PLCData.W.LBL_JIEDIAN[STEP0&0xFF]=JIE_DIAN;
				break;
			}
			case 0xD6://SBR_n子程序入口
			{
				temp1++;
				PLCData.W.SBR_STEP[STEP0&0xFF]=temp1;
				PLCData.W.SBR_JIEDIAN[STEP0&0xFF]=JIE_DIAN;
				break;
			}
			case 0xE1://EU//三菱MEP//	松下DF
			case 0xE2://ED//三菱MEF//	松下DF/
			{
				JIE_DIAN++;
				temp1++;break;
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
				temp1+=2;break;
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
				temp1+=3;break;
			}
				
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
						temp1++;break;
					}
					
					case 0x09://FE 09 00 80 0A 00 80 14////DECO  VB10  VW20 
					case 0x0A://FE 0A 00 80 14 00 80 0A////ENCO  VW20  VB10		
					case 0x0F://TOF关断延时定时器	//FE0F
					case 0x10://CTD//FE10
									
					case 0x12://FE11-MUL_I//
					
					case 0x14://FE11-DIV_I//
					
					case 0x1F://FE1F-SET_BIT
					case 0x20://FE20-SETI_Qm.n
					case 0x21://FE21-RST_BIT
					case 0x22://FE22-RSTI_Qm.n
					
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
						temp1+=2;break;
					}
					
					case 0x11://FE11-MUL_DI//
					case 0x13://FE11-DIV_DI//
					case 0x15:////FE 15 00 80 C8 00 80 1E 40 03////BLKMOV_D  VD200,VD30,3
					case 0x16://FE16-FOR(NEXT)//
					case 0x17:////FE 17 00 80 64 00 80 6E 40 03////BLKMOV_B  VB100,VB110,3
					case 0x18:////FE 18 00 80 64 00 80 78 40 06////BLKMOV_W  VW100,VW120,6
					case 0x19://FE 19 00 80 0A 00 87 D0 40 17////FILL_N  VW10,VW2000,23
					case 0x1C://FE 1C 00 80 0A 00 80 C8 00 81 2C////TBL_FIND  VW10,VW200,VW300 
					case 0x32://FE32-ADD_R//
					case 0x33://FE32-SUB_R//
					case 0x34://FE32-MUL_R//
					case 0x35://FE32-DIV_R//

					case 0x58://LDD<>
					case 0x59://LDD<
					case 0x5A://LDD>

					case 0x5B://ANDD<>
					case 0x5C://ANDD<
					case 0x5D://ANDD>

					case 0x5E://ORD<>
					case 0x5F://ORD<
					case 0x60://ORD>	
						
					case 0x36://FE 36 00 80 14 80 16////DI_R  VD20  VD22
					case 0x37://FE 37 00 80 06 80 08////TRUNC  VD6 VD8
					case 0x43://FE 43 00 80 02 80 04////ROUND  VD2 VD4	
					case 0x6D://FE 6D 00 80 1E 80 14////DI_I  VD30  VW20
					{	
						temp1+=3;break;	
					}
					default:break;
				}
				break;
			}
			default:temp1++;break;
		}
	}while((STEP0!=0xFFFFFFFF)&&(temp1<0x4000));
}


void PLC_Table(void)
{
	vu16 temp1=0;
	vu16 temp2=1;
	vu32 STEP0=0;
	vu32 addr=(u32)PLC_PROG_TABLE;
	PLC_PROG_TEMP[0]=0;
	do{
		STEP0=PLC_PROG_NEW[temp1];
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
			
			
			case 0xA5://0xA5-WOR//监视看门狗复位
				
			
			case 0xB1://INC_W
			case 0xB2://INC_DW
			case 0xB3://DEC_W			
			case 0xB4://DEC_DW
				
			case 0xBE://INV_W
			case 0xBF://INV_DW
			
			case 0xC3://C3 44 04 FF////HDEF  4  255
						
			case 0xC8://C8 0C 80 14////BCD_I  VW20
			case 0xC9://C9 0C 80 02////I_BCD  VW2
			case 0xCA://LSCR//装载SCR步//CA 30 01 
			case 0xCB://SCRT//SCR步转换//CB 30 01 
			case 0xCC://0xCC-SCRE//SCR步结束//
			
			case 0xCE://CE 44 03 09////ATCH  INT3  9
			case 0xCF://CF 4C FF////DTCH  255
			
			case 0xD1://D1 0C 80 C8////SET_RTC   VB200 		
			case 0xD3://JMP跳转
			case 0xD5://CALL呼叫子程序
				
			case 0xDB://DB 0C 80 64////READ_RTC  VB100 
			case 0xDC://ALD//ANB//ANS
			case 0xDD://OLD//ORB//ORS				
			case 0xDE://LPS
			case 0xDF://LRD	
			case 0xE0://LPP
			
			case 0xE3://NOT//INV
				
			case 0xE4://CRETI	//中断条件返回
			case 0xE5://RETI	//中断程序返回
			case 0xE6://DISI	//中断禁止
			case 0xE7://ENI		//中断允许
			case 0xE8://NEXT(FOR_NEXT)//循环体结束
			case 0xE9://RET		//子程序返回
			case 0xEA://CRET	//子程序条件返回
			case 0xEC://0xEC-STOP//RUN-->STOP模式转换
			case 0xED://END
			case 0xEE://CEND
			case 0xEF://SWAP_W//高低字节交换	
			case 0xF0://NOP
			
			case 0xF4://INV_B
			case 0xF5://INC_B
			case 0xF6://DEC_B
			
			case 0xF7://0xF7-AENO//指令完成ENO与操作//
			{
				temp1++;break;
			}
				
			case 0xCD://INT_n中断程序入口
			case 0xD4://LBL跳转标号开始
			case 0xD6://SBR_n子程序入口

			case 0xE1://EU//三菱MEP//	松下DF
			case 0xE2://ED//三菱MEF//	松下DF/
			{
				temp1++;break;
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
				temp1+=2;break;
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
				temp1+=3;break;
			}
				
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
						temp1++;break;
					}
					
					case 0x09://FE 09 00 80 0A 00 80 14////DECO  VB10  VW20 
					case 0x0A://FE 0A 00 80 14 00 80 0A////ENCO  VW20  VB10
					case 0x0F://TOF关断延时定时器	//FE0F
					case 0x10://CTD//FE10
									
					case 0x12://FE11-MUL_I//
					
					case 0x14://FE11-DIV_I//
					
					case 0x1F://FE1F-SET_BIT
					case 0x20://FE20-SETI_Qm.n
					case 0x21://FE21-RST_BIT
					case 0x22://FE22-RSTI_Qm.n
					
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
						temp1+=2;break;
					}
					
					case 0x11://FE11-MUL_DI//
					case 0x13://FE11-DIV_DI//
					case 0x15:////FE 15 00 80 C8 00 80 1E 40 03////BLKMOV_D  VD200,VD30,3
					case 0x16://FE16-FOR(NEXT)//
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
						temp1+=3;break;	
					}
					
					default:break;
				}
				break;
			}
			default:temp1++;break;
		}
		if((temp2&0x01)==0)
			PLC_PROG_TEMP[temp2>>1]=temp1;
		else//if((temp2&0x01)==1)
			PLC_PROG_TEMP[temp2>>1] +=(temp1<<16);
		temp2++;
		if(temp2>=0x400)
		{
			temp2=0;
			STM32FLASH_Write(addr,(u16*)PLC_PROG_TEMP,0x400);
			addr=addr+0x800;
		}
	}while((STEP0!=0xFFFFFFFF)&&(temp1<0x4000));
	if(temp2>0)
	{
		STM32FLASH_Write(addr,(u16*)PLC_PROG_TEMP,temp2);
	}
}

//由PLC_PROG_OLD指令编码转换为PLC_PROG_NEW
void PLC_Prog_Update(void)
{
	vu32 addr;
	vu16 new2;
	vu16 old1;
	vu16 length;
	u16 temp0; 
	u16 temp1;
	u16 temp2;
	u16 temp3; 
	u16 temp4; 
	u32 temp5; 
	u32 temp6; 
	temp0=0x2F0;
	temp1=PLC_SYS1[temp0];
	if(temp1!=0xFF)//PLC_SYS1[0x2F0]!=0xFF,说明程序未转换
	{
		addr=(u32)PLC_PROG_NEW;
		new2=0;
		old1=0x22;
		temp2=0;
		temp5=0; 
		temp6=0;
		length=(PLC_PROG_OLD[old1]<<8)+PLC_PROG_OLD[old1+1]+0x24;//length=(PLC_PROG_OLD[0x22]<<8)+PLC_PROG_OLD[0x23]+0x24;
		old1+=0x09;//old1=0x22+0x09=0x2B;
		do{
			temp0 = PLC_PROG_OLD[old1];
			old1++;
			if((temp0>>4)<7)//  temp0=0x/1x/2x/3x/4x/5x/6x/;//LD-LDN-AND-ANDN-OR-ORN-OUT I-Q-M-S-T-C-SM(0~63)
			{
				temp1 = PLC_PROG_OLD[old1];
				old1++;
				switch(temp0&0x0F)
				{
					case 0:
					case 1:temp2=0;break;//I0.0~I15.7//输入继电器
					case 2:
					case 3:temp2=1;break;//Q0.0~Q15.7//输出继电器
					case 4:
					case 5:temp2=2;break;//M0.0~M31.7//中间继电器
					case 6:
					case 7:temp2=3;break;//S0.0~S31.7//状态继电器
					case 8:
					case 9:temp2=6;break;//SM0.0~SM63.7//特殊中间继电器
					case 0x0A:
					case 0x0B:temp2=4;break;//T0~T255//时间继电器//定时器
					case 0x0C:
					case 0x0D:temp2=5;break;//C0~C255//计数器
				}
				temp3 = (temp1>>6) + ((temp0&0x01)<<2);//temp3 = (temp1/0x40) + ((temp0&0x01)*4);
				temp5 = ((temp1&0x3F)<<3) + temp3;//temp5 = ((temp1&0x0F)<<3) + ((temp1&0x30)<<3) + temp3;//temp5 = ((temp1&0x0F)*8) + (((temp1>>4)&0x3)*0x80) + temp3;
				PLC_PROG_TEMP[new2] = ((temp0&0xF0)<<20) + (temp2<<8) + temp5;//0F000000 
				new2++;
			}
			else if((temp0>>4)==8)//  temp0=80/81/82/83/84/85/86/;//LD-LDN-AND-ANDN-OR-ORN-OUT SM(64-)-V-L
			{                     //  temp0=87/88/89/8A/8B/8C/8D/;//LDI-LDNI-ANDI-ANDNI-ORI-ORNI(Im.n)-OUTI(Qm.n)
				temp6=BIT_ADDR_BY(old1);
				old1 += temp6>>24;
				PLC_PROG_TEMP[new2] = ((temp0&0x0F)<<24) + (temp6&0xFFFF);
					//                    功能码/操作类型     位元件        
				new2++;
			}
			else//if((temp0>>4)>8)
			{
				switch(temp0)
				{
					case 0x90://LDW=
					case 0x92://ANDW=
					case 0x94://ORW=			
					case 0x96://LDW<=
					case 0x98://LDW>=
					case 0x9A://ANDW<=
					case 0x9C://ANDW>=
					case 0x9E://ORW<=
					case 0xA0://ORW>=
				
					case 0xA6://TON接通延时定时器
					case 0xA7://TONR有记忆接通延时定时器
					case 0xA8://0xA8-CTU//A8 44 00 0C 00 FC 
					case 0xA9://0xA9-CTUD
					
					case 0xFA://FA 00 80 1E 80 64////AD_T_TBL  VW30,VW100
					case 0xFB://FB 00 80 0A 80 14////LIFO  VW10,VW20
					case 0xFC://FC 00 80 14 80 0A////FIFO  VW20,VW10
					
					{
						temp1 = PLC_PROG_OLD[old1];//常数、变量标志
						old1++;
						if((temp1>>4)==4)//第一操作数为常数
						{
							temp5 = (PLC_PROG_OLD[old1]<<8) + PLC_PROG_OLD[old1+1];
							old1 +=2;
						}
						else if((temp1>>4)==0)//第一操作数为变量
						{
							temp5 = BYTE_ADDR_BY(old1);
							old1 += temp5>>24;
							temp5 &= 0xFFFF;
						}
						
						if((temp1&0x0F)==4)//第二操作数为常数
						{
							temp6 = (PLC_PROG_OLD[old1]<<8) + PLC_PROG_OLD[old1+1];
							old1 +=2;
						}
						else if((temp1&0x0F)==0)//第二操作数为变量
						{
							temp6 = BYTE_ADDR_BY(old1);
							old1 += temp6>>24;
							temp6 &= 0xFFFF;
						}
						
						PLC_PROG_TEMP[new2] = (temp0<<24) + temp1;
						PLC_PROG_TEMP[new2+1] = (temp5<<16) + temp6;
						new2+=2;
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
										
					case 0xD0://D0 04 80 C8 03////NETR  VB200 3
					case 0xD2://D2 04 80 64 02////XMT  VB100 2 
					case 0xD7://D7 04 80 50 04////NETW  VB80 4 
					case 0xEB://EB 04 80 78 01////RCV  VB120 1 
					{
						temp1 = PLC_PROG_OLD[old1];//常数、变量标志
						old1++;
						if((temp1>>4)==4)//第一操作数为常数
						{
							temp5 = PLC_PROG_OLD[old1];
							old1 ++;
						}
						else if((temp1>>4)==0)//第一操作数为变量
						{
							temp5 = BYTE_ADDR_BY(old1);
							old1 += temp5>>24;
							temp5 &= 0xFFFF;
						}
						
						if((temp1&0x0F)==4)//第二操作数为常数
						{
							temp6 = PLC_PROG_OLD[old1];
							old1 ++;
						}
						else if((temp1&0x0F)==0)//第二操作数为变量
						{
							temp6 = BYTE_ADDR_BY(old1);
							old1 += temp6>>24;
							temp6 &= 0xFFFF;
						}
						
						PLC_PROG_TEMP[new2] = (temp0<<24) + temp1;
						PLC_PROG_TEMP[new2+1] = (temp5<<16) + temp6;
						new2+=2;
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
						temp1 = PLC_PROG_OLD[old1];//常数、变量标志
						old1++;
						if((temp1>>4)==4)//第一操作数为常数
						{
							temp5 = (PLC_PROG_OLD[old1]<<24) + (PLC_PROG_OLD[old1+1]<<16) + (PLC_PROG_OLD[old1+2]<<8) + PLC_PROG_OLD[old1+3];
							old1 +=4;
						}
						else if((temp1>>4)==0)//第一操作数为变量
						{
							temp5 = BYTE_ADDR_BY(old1);
							old1 += temp5>>24;
							temp5 &= 0xFFFF;
						}
						
						if((temp1&0x0F)==4)//第二操作数为常数
						{
							temp6 = (PLC_PROG_OLD[old1]<<24) + (PLC_PROG_OLD[old1+1]<<16) + (PLC_PROG_OLD[old1+2]<<8) + PLC_PROG_OLD[old1+3];
							old1 +=4;
						}
						else if((temp1&0x0F)==0)//第二操作数为变量
						{
							temp6 = BYTE_ADDR_BY(old1);
							old1 += temp6>>24;
							temp6 &= 0xFFFF;
						}
						
						PLC_PROG_TEMP[new2] = (temp0<<24) + temp1;
						PLC_PROG_TEMP[new2+1] = temp5;
						PLC_PROG_TEMP[new2+2] = temp6;
						new2+=3;
						break;
					}
							
					
					case 0xB1://0xB1-INC_W
					case 0xB2://0xB2-INC_DW
					case 0xB3://0xB3-DEC_W
					case 0xB4://0xB4-DEC_DW
					
					case 0xBE://0xBE-INV_W
					case 0xBF://0xBF-INV_DW
					
					case 0xC8://C8 0C 80 14////BCD_I  VW20
					case 0xC9://C9 0C 80 02////I_BCD  VW2
						
					case 0xCF://CF 4C FF////DTCH  255
					
					case 0xD1://D1 0C 80 C8////SET_RTC   VB200 
					case 0xDB://DB 0C 80 64////READ_RTC  VB100 

						
					case 0xEF://SWAP_W
					
					case 0xF4://0xF4-INV_B
					case 0xF5://0xF5-INC_B
					case 0xF6://0xF6-DEC_B
					{
						temp1 = PLC_PROG_OLD[old1];
						old1++;
						
						if(temp1==0x0C)////操作数为变量
						{
							temp5 = BYTE_ADDR_BY(old1);
							old1 += temp5>>24;
							temp5 &= 0xFFFF;
						}
						else if(temp1==0x4C)////操作数为常数
						{
							temp5 = PLC_PROG_OLD[old1];
							old1++;
						}
						
						PLC_PROG_TEMP[new2] = (temp0<<24) + (temp1<<16) + temp5;//abcdefgh//ab功能码决定操作类型//cd//efgh作用对象
						new2++;
						break;
					}

					case 0xD8://MOV_B
					case 0xF1://AND_B//F1 00 80 64 80 C8// 
					case 0xF2://OR_B //F2 00 80 C8 F0 80 10 04 
					case 0xF3://XOR_B//F3 00 80 C8 F0 80 10 04 
					{
						temp1 = PLC_PROG_OLD[old1];
						old1++;
						if(temp1==0x00)//源操作数为变量
						{
							temp5 = BYTE_ADDR_BY(old1);
							old1 += temp5>>24;
							temp5 &= 0xFFFF;
						}
						else if(temp1==0x40)//源操作数为常数
						{
							temp5 = PLC_PROG_OLD[old1];
							old1++;
						}
						temp6 = BYTE_ADDR_BY(old1);
						old1 += temp6>>24;
						temp6 &= 0xFFFF;
						PLC_PROG_TEMP[new2] = (temp0<<24) + (temp1<<16) + temp6;//abcdefgh//ab操作码功能码//cd源操作数常数变量标志//efgh目标操作数
						PLC_PROG_TEMP[new2+1] = temp5;                          //000000ij//源操作数
						new2+=2;//MOV_B二步指令//第二步指令中高字为源操作数、低字为目标操作数
						break;  
					}
					
					case 0xAA://ADD_I //AA 40 00 68 80 68 
					case 0xAC://SUB_I //AC 40 10 04 80 C8 
					case 0xAE://AE 00 80 04 80 06////MUL  VW4,VD6
					case 0xAF://AF 00 80 04 80 06////DIV  VW4,VD6
					{
						temp1 = PLC_PROG_OLD[old1];
						old1++;
						if(temp1==0x00)//源操作数为变量
						{
							temp5 = BYTE_ADDR_BY(old1);
							old1 += temp5>>24;
							temp5 &= 0xFFFF;
						}
						else if(temp1==0x40)//源操作数为常数
						{
							temp5 = (PLC_PROG_OLD[old1]<<8) + PLC_PROG_OLD[old1+1];
							old1+=2;
						}
						temp6 = BYTE_ADDR_BY(old1);
						old1 += temp6>>24;
						temp6 &= 0xFFFF;
						PLC_PROG_TEMP[new2] = (temp0<<24) + (temp1<<16) + temp6;//abcdefgh//ab操作码功能码//cd源操作数常数变量标志//efgh目标操作数
						PLC_PROG_TEMP[new2+1] = temp5;                          //0000ijkl//源操作数
						new2+=2;//MOV_W二步指令//第二步指令中高字为源操作数、低字为目标操作数
						break;  
					}					
					case 0xB8://AND_W//B8 40 01 64 80 C8
					case 0xBA://OR_W//BA 00 80 C8 F0 80 10 04 
					case 0xBC://XOR_W//BC 40 00 C8 F0 80 10 04 
					case 0xD9://MOV_W	
					{
						temp1 = PLC_PROG_OLD[old1];
						old1++;
						if(temp1==0x00)//源操作数为变量
						{
							temp5 = BYTE_ADDR_BY(old1);
							old1 += temp5>>24;
							temp5 &= 0xFFFF;
						}
						else if(temp1==0x40)//源操作数为常数
						{
							temp5 = (PLC_PROG_OLD[old1+1]<<8) + PLC_PROG_OLD[old1];
							old1+=2;
						}
						temp6 = BYTE_ADDR_BY(old1);
						old1 += temp6>>24;
						temp6 &= 0xFFFF;
						PLC_PROG_TEMP[new2] = (temp0<<24) + (temp1<<16) + temp6;//abcdefgh//ab操作码功能码//cd源操作数常数变量标志//efgh目标操作数
						PLC_PROG_TEMP[new2+1] = temp5;                          //0000ijkl//源操作数
						new2+=2;//MOV_W二步指令//第二步指令中高字为源操作数、低字为目标操作数
						break;  
					}
					case 0xAB://ADD_DI//AB 00 80 6C 80 68 
					case 0xAD://SUB_DI//AD 40 00 00 10 04 80 C8
					{
						temp1 = PLC_PROG_OLD[old1];
						old1++;
						if(temp1==0x00)//源操作数为变量
						{
							temp5 = BYTE_ADDR_BY(old1);
							old1 += temp5>>24;	
							temp5 &= 0xFFFF;
						}
						else if(temp1==0x40)//源操作数为常数
						{
							temp5 = (PLC_PROG_OLD[old1]<<24) + (PLC_PROG_OLD[old1+1]<<16) + (PLC_PROG_OLD[old1+2]<<8) + PLC_PROG_OLD[old1+3];
							old1+=4;
						}
						temp6 = BYTE_ADDR_BY(old1);
						old1 += temp6>>24;
						temp6 &= 0xFFFF;
						PLC_PROG_TEMP[new2] = (temp0<<24) + (temp1<<16) + temp6;
						PLC_PROG_TEMP[new2+1] = temp5;
						new2+=2;//MOV_DW二步指令//
						break;  
					}	
					case 0xB9://AND_DW//B9 00 80 C8 F0 80 10 04 
					case 0xBB://OR_DW//BB 00 80 C8 F0 80 10 04 
					case 0xBD://XOR_DW//BD 40 00 00 00 22 80 C8	
					case 0xDA://MOV_DW
					{
						temp1 = PLC_PROG_OLD[old1];
						old1++;
						if(temp1==0x00)//源操作数为变量
						{
							temp5 = BYTE_ADDR_BY(old1);
							old1 += temp5>>24;	
							temp5 &= 0xFFFF;
						}
						else if(temp1==0x40)//源操作数为常数
						{
							temp5 =  PLC_PROG_OLD[old1] + (PLC_PROG_OLD[old1+1]<<8) + (PLC_PROG_OLD[old1+2]<<16) + (PLC_PROG_OLD[old1+3]<<24);
							old1+=4;
						}
						temp6 = BYTE_ADDR_BY(old1);
						old1 += temp6>>24;
						temp6 &= 0xFFFF;
						PLC_PROG_TEMP[new2] = (temp0<<24) + (temp1<<16) + temp6;
						PLC_PROG_TEMP[new2+1] = temp5;
						new2+=2;//MOV_DW二步指令//
						break;  
					}
					case 0xC3://C3 44 04 FF////HDEF  4  255
					case 0xCE://CE 44 03 09////ATCH  INT3  9
					{
						temp1=PLC_PROG_OLD[old1];
						old1++;
						temp2=PLC_PROG_OLD[old1];
						old1++;
						temp3=PLC_PROG_OLD[old1];
						old1++;
						PLC_PROG_TEMP[new2] = (temp0<<24) + (temp1<<16) + (temp2<<8) + temp3;//
						new2++;					
						break;
					}
					case 0xCA://LSCR//装载SCR步//CA 30 01 
					case 0xCB://SCRT//SCR步转换//CB 30 01 
					{
						temp1=PLC_PROG_OLD[old1];
						old1++;
						temp2=PLC_PROG_OLD[old1];
						old1++;
						PLC_PROG_TEMP[new2] = (temp0<<24) + ((temp1&0x0F)>>1) + (temp2<<3);//
						new2++;					
						break;
					}
					case 0xCD://INT_n中断程序入口
					case 0xD3://JMPn跳转
					case 0xD4://LBLn跳转标号
					case 0xD5://CALL SBRn呼叫子程序
					case 0xD6://SBR_n子程序入口
					{
						temp1=PLC_PROG_OLD[old1];
						old1++;
						temp2=PLC_PROG_OLD[old1];
						old1++;
						PLC_PROG_TEMP[new2] = (temp0<<24) + (temp1<<8) + temp2;//
						new2++;					
						break;
					}
					case 0xA5://0xA5-WOR//监视看门狗复位
					case 0xCC://0xCC-SCRE//SCR步结束//
					case 0xDC://0xDC-ALD//块与
					case 0xDD://0xDD-OLD//块或
					case 0xDE://0xDE-LPS//压栈
					case 0xDF://0xDF-LRD//读栈
					case 0xE0://0xE0-LPP//出栈
					case 0xE1://0xE1-EU//
					case 0xE2://0xE2-ED//
					case 0xE3://0xE3-NOT//取反
					case 0xE4://CRETI	//中断条件返回
					case 0xE5://RETI	//中断程序返回
					case 0xE6://DISI	//中断禁止
					case 0xE7://ENI		//中断允许
					case 0xE8://NEXT(FOR_NEXT)//循环体结束
					case 0xE9://RET		//子程序返回
					case 0xEA://CRET	//子程序条件返回
					case 0xEC://0xEC-STOP//RUN-->STOP模式转换
					case 0xED://0xED-END//结束
					case 0xEE://0xEE-CEND//条件结束
					case 0xF7://0xF7-AENO//指令完成ENO与操作//
					{
						PLC_PROG_TEMP[new2] = temp0<<24;
						new2++;
						break;
					}
					
					case 0xF0://NOP
					{
						temp1 = PLC_PROG_OLD[old1];
						old1++;
						PLC_PROG_TEMP[new2] = (temp0<<24) + temp1;
						new2++;
						break;
					}
					case 0xFE:
					{
						temp1 = PLC_PROG_OLD[old1];
						old1++;
						switch(temp1)
						{
							case 0x09://FE 09 00 80 0A 00 80 14////DECO  VB10  VW20 
							case 0x31://FE 31 00 80 1E 00 80 1E////SEG   VB30  VB30 
							{
								temp2=PLC_PROG_OLD[old1];
								old1++;
								if(temp2==0x40)//常数
								{
									temp5=PLC_PROG_OLD[old1];
									old1++;
								}
								else if(temp2==0x00)//变量
								{
									temp5 = BYTE_ADDR_BY(old1);
									old1 += temp5>>24;
								}
								
								temp3=PLC_PROG_OLD[old1];
								old1++;
								if(temp3==0x40)//常数
								{
									temp6=PLC_PROG_OLD[old1];
									old1++;
								}
								else if(temp3==0x00)//变量
								{
									temp6 = BYTE_ADDR_BY(old1);
									old1 += temp6>>24;
								}
								
								PLC_PROG_TEMP[new2] = (temp0<<24) + (temp1<<16) + (temp2<<8) + temp3;;
								PLC_PROG_TEMP[new2+1] = (temp5<<16) + (temp6&0xFFFF);
								new2+=2;
								break;
							}
							case 0x0A://FE 0A 00 80 14 00 80 0A////ENCO  VW20  VB10
							{
								temp2=PLC_PROG_OLD[old1];
								old1++;
								if(temp2==0x40)//常数
								{
									temp5=(PLC_PROG_OLD[old1]<<8) + PLC_PROG_OLD[old1+1];
									old1+=2;
								}
								else if(temp2==0x00)//变量
								{
									temp5 = BYTE_ADDR_BY(old1);
									old1 += temp5>>24;
								}
								
								temp3=PLC_PROG_OLD[old1];
								old1++;
								if(temp3==0x40)//常数
								{
									temp6=(PLC_PROG_OLD[old1]<<8) + PLC_PROG_OLD[old1+1];
									old1+=2;
								}
								else if(temp3==0x00)//变量
								{
									temp6 = BYTE_ADDR_BY(old1);
									old1 += temp6>>24;
								}
								
								PLC_PROG_TEMP[new2] = (temp0<<24) + (temp1<<16) + (temp2<<8) + temp3;;
								PLC_PROG_TEMP[new2+1] = (temp5<<16) + (temp6&0xFFFF);
								new2+=2;
								break;
							}
							case 0x0D://FE 0D 44 00 DE////PLS  222
							case 0x0E://FE 0E 44 09 FB////HSC  2555 
							{
								old1++;
								temp3=PLC_PROG_OLD[old1];
								old1++;
								temp4=PLC_PROG_OLD[old1];
								old1++;
								PLC_PROG_TEMP[new2] = (temp0<<24) + (temp1<<16) + (temp3<<8) +temp4;//
								new2++;					
								break;
							}
							case 0x0F://TOF关断延时定时器	//FE0F
							case 0x10://CTD减计数器			//FE10
							{
								temp2 = PLC_PROG_OLD[old1];//常数、变量标志
								old1++;
								old1++;
								temp3 = PLC_PROG_OLD[old1];//计数器编号
								old1++;
								if(temp2==0x44)
								{
									temp5 = (PLC_PROG_OLD[old1]<<8)+PLC_PROG_OLD[old1+1];
									old1+=2;
								}
								else if(temp2==0x40)
								{
									temp5 = BYTE_ADDR_BY(old1);
									old1 += temp5>>24;
									temp5 &= 0xFFFF;
								}
								PLC_PROG_TEMP[new2] = (temp0<<24) + (temp1<<16) +temp2;
								PLC_PROG_TEMP[new2+1] = (temp3<<16) + temp5;
								new2+=2;
								break;
							}		
							case 0x11://FE11//MUL_DI  //FE 11 40 00 00 10 04 80 C8 
							case 0x13://FE13//DIV_DI  //FE 13 40 10 04 80 C8 
							{
								temp2 = PLC_PROG_OLD[old1];//常数、变量标志
								old1++;
								if(temp2==0x40)
								{
									temp5 = (PLC_PROG_OLD[old1]<<24)+(PLC_PROG_OLD[old1+1]<<16)+(PLC_PROG_OLD[old1+2]<<8)+PLC_PROG_OLD[old1+3];
									old1 += 4;
								}
								else if(temp2==0x00)
								{
									temp5 = BYTE_ADDR_BY(old1);
									old1 += temp5>>24;
									temp5 &= 0xFFFF;
								}
								temp6 = BYTE_ADDR_BY(old1);
								old1 += temp6>>24;
								temp6 &= 0xFFFF;
								
								PLC_PROG_TEMP[new2] = (temp0<<24) + (temp1<<16) +temp2;
								PLC_PROG_TEMP[new2+1] = temp5;
								PLC_PROG_TEMP[new2+2] = temp6;
								new2+=3;
								break;
							}
								
							case 0x12://FE12//MUL_I   //FE 12 40 00 00 10 04 80 C8 
							case 0x14://FE14//DIV_I   //FE 14 40 10 04 80 CC 
							{
								temp2 = PLC_PROG_OLD[old1];//常数、变量标志
								old1++;
								if(temp2==0x40)
								{
									temp5 = (PLC_PROG_OLD[old1]<<8)+PLC_PROG_OLD[old1+1];
									old1+=2;
								}
								else if(temp2==0x00)
								{
									temp5 = BYTE_ADDR_BY(old1);
									old1 += temp5>>24;
									temp5 &= 0xFFFF;
								}
								temp6 = BYTE_ADDR_BY(old1);
								old1 += temp6>>24;
								temp6 &= 0xFFFF;
								
								PLC_PROG_TEMP[new2] = (temp0<<24) + (temp1<<16) +temp2;
								PLC_PROG_TEMP[new2+1] = (temp5<<16) + (temp6&0xFFFF);
								new2+=2;
								break;
							}
							
							case 0x15:////FE 15 00 80 C8 00 80 1E 40 03   ////BLKMOV_D  VD200,VD30,3
							case 0x17:////FE 17 00 80 64 00 80 6E 40 03   ////BLKMOV_B  VB100,VB110,3
							case 0x18:////FE 18 00 80 64 00 80 78 40 06   ////BLKMOV_W  VW100,VW120,6
							{
								old1++;////第一操作数肯定为变量
								temp5 = BYTE_ADDR_BY(old1);
								old1 += temp5>>24;
								old1++;////第二操作数肯定为变量
								temp6 = BYTE_ADDR_BY(old1);
								old1 += temp6>>24;
								temp2 = PLC_PROG_OLD[old1];//常数、变量标志
								old1++;
								
								PLC_PROG_TEMP[new2] = (temp0<<24) + (temp1<<16) + temp2;;
								PLC_PROG_TEMP[new2+1] = (temp5<<16) + (temp6&0xFFFF);
								if(temp2==0x40)//常数
								{
									temp5 = PLC_PROG_OLD[old1];//
									old1++;
								}
								else if(temp2==0x00)//变量
								{
									temp5 = BYTE_ADDR_BY(old1);
									old1 += temp5>>24;
									temp5 = temp5&0xFFFF;
								}
								PLC_PROG_TEMP[new2+2] = temp5;
								new2+=3;
								break;
							}
							case 0x16://FE16//FOR(NEXT)//FE 16 00 20 0A 44 00 C8 00 30 1E 
							{
								old1++;//FOR指令第一个操作数必为变量
								temp5 = BYTE_ADDR_BY(old1);
								old1 += temp5>>24;
								PLC_PROG_TEMP[new2] = (temp0<<24) + (temp1<<16) +(temp5&0xFFFF);
								
								temp2 = PLC_PROG_OLD[old1];//常数、变量标志
								old1++;
								if(temp2==0x44)
								{
									temp5 = (PLC_PROG_OLD[old1]<<8)+PLC_PROG_OLD[old1+1];
									old1+=2;
								}
								else if(temp2==0x00)
								{
									temp5 = BYTE_ADDR_BY(old1);
									old1 += temp5>>24;
									temp5 &= 0xFFFF;
								}
								PLC_PROG_TEMP[new2+1] = (temp2<<16) +temp5;
								
								temp2 = PLC_PROG_OLD[old1];//常数、变量标志
								old1++;
								if(temp2==0x44)
								{
									temp6 = (PLC_PROG_OLD[old1]<<8)+PLC_PROG_OLD[old1+1];
									old1+=2;
								}
								else if(temp2==0x00)
								{
									temp6 = BYTE_ADDR_BY(old1);
									old1 += temp6>>24;
									temp6 &= 0xFFFF;
								}
								PLC_PROG_TEMP[new2+2] = (temp2<<16) +temp6;
								
								new2+=3;
								break;
							}
							case 0x19://FE 19 00 80 0A 00 87 D0 40 17////FILL_N  VW10,VW2000,23
							case 0x1C://FE 1C 00 80 0A 00 80 C8 00 81 2C////TBL_FIND  VW10,VW200,VW300 
							{
								break;
							}
							case 0x1F://FE1F-SET_BIT
							case 0x20://FE20-SETI_Qm.n
							case 0x21://FE21-RST_BIT
							case 0x22://FE22-RSTI_Qm.n
							{
								old1++;
								temp5 = BIT_ADDR_BY(old1);
								old1 += temp5>>24;
								temp2 = PLC_PROG_OLD[old1];
								old1++;
								if(temp2==0x00)//
								{
									temp6 = BYTE_ADDR_BY(old1);
									old1 += temp6>>24;
								}
								else if(temp2==0x40)//
								{
									temp6 = PLC_PROG_OLD[old1];
									old1++;
								}
								PLC_PROG_TEMP[new2] = (temp0<<24) + (temp1<<16) + (temp6&0xFFFF);
								//                     0xFE          0x1F/0x21     作用位数
								PLC_PROG_TEMP[new2+1] = (temp2<<24) + (temp5&0xFFFFFF);
								//                      位数源常数/变量标志  作用起始位地址
								new2+=2;
								break;
							}
							case 0x25://ROR_B
							case 0x26://ROL_B
							case 0x27://SHR_B
							case 0x28://SHL_B
							case 0x29://ROR_W
							case 0x2A://ROL_W
							case 0x2B://ROR_DW
							case 0x2C://ROL_DW
							case 0x2D://SHR_W
							case 0x2E://SHL_W
							case 0x2F://SHR_DW
							case 0x30://SHL_DW
							{
								old1++;
								temp5 = BYTE_ADDR_BY(old1);
								old1 += temp5>>24;
								temp2 = PLC_PROG_OLD[old1];
								old1++;
								if(temp2==0x00)
								{
									temp6 = BYTE_ADDR_BY(old1);
									old1 += temp6>>24;
								}
								else if(temp2==0x40)
								{
									temp6 = PLC_PROG_OLD[old1];
									old1++;
								}
								PLC_PROG_TEMP[new2] = (temp0<<24) + (temp1<<16) + temp2;
								PLC_PROG_TEMP[new2+1] = (temp5<<16) + (temp6&0xFFFF);
								new2+=2;
								break;
							}
							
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
								
							case 0x6A://FE 6A 00 80 0A 80 14////B_I  VB10 VW20 
							
							case 0x71://FE 71 00 00 0C 80 C8////MOV_BIR  IB12,VB200
							case 0x72://FE 72 00 80 64 10 0F////MOV_BIW  VB100,QB15
							{
								temp2 = PLC_PROG_OLD[old1];//常数、变量标志
								old1++;
								if((temp2>>4)==4)//第一操作数为常数
								{
									temp5 = PLC_PROG_OLD[old1];
									old1 ++;
								}
								else if((temp2>>4)==0)//第一操作数为变量
								{
									temp5 = BYTE_ADDR_BY(old1);
									old1 += temp5>>24;
									temp5 &= 0xFFFF;
								}
								
								if((temp2&0x0F)==4)//第二操作数为常数
								{
									temp6 = PLC_PROG_OLD[old1];
									old1 ++;
								}
								else if((temp2&0x0F)==0)//第二操作数为变量
								{
									temp6 = BYTE_ADDR_BY(old1);
									old1 += temp6>>24;
									temp6 &= 0xFFFF;
								}
								
								PLC_PROG_TEMP[new2] = (temp0<<24) + (temp1<<16) + temp2;
								PLC_PROG_TEMP[new2+1] = (temp5<<16) + temp6;
								new2+=2;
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
								
							case 0x6B://FE 6B 00 80 14 80 0A////I_B  VW20 VB10 
							case 0x6C://FE 6C 00 80 14 80 1E////I_DI  VW20 VD30 
							case 0x8C://FE 8C 00 8B B8 8B BC////CAL_ITIME  VD3000,VD3004 
							{
								temp2 = PLC_PROG_OLD[old1];//常数、变量标志
								old1++;
								if((temp2>>4)==4)//第一操作数为常数
								{
									temp5 = (PLC_PROG_OLD[old1]<<8) + PLC_PROG_OLD[old1+1];
									old1 +=2;
								}
								else if((temp2>>4)==0)//第一操作数为变量
								{
									temp5 = BYTE_ADDR_BY(old1);
									old1 += temp5>>24;
									temp5 &= 0xFFFF;
								}
								
								if((temp2&0x0F)==4)//第二操作数为常数
								{
									temp6 = (PLC_PROG_OLD[old1]<<8) + PLC_PROG_OLD[old1+1];
									old1 +=2;
								}
								else if((temp2&0x0F)==0)//第二操作数为变量
								{
									temp6 = BYTE_ADDR_BY(old1);
									old1 += temp6>>24;
									temp6 &= 0xFFFF;
								}
								
								PLC_PROG_TEMP[new2] = (temp0<<24) + (temp1<<16) + temp2;
								PLC_PROG_TEMP[new2+1] = (temp5<<16) + temp6;
								new2+=2;
								break;
							}
							
							
							
							case 0x58://LDD<>			
							case 0x59://LDD<
							case 0x5A://LDD>
							case 0x5B://ANDD<>
							case 0x5C://AND<
							case 0x5D://AND>
							case 0x5E://ORD<>
							case 0x5F://ORD<
							case 0x60://ORD>
							
							case 0x36://FE 36 00 80 14 80 16////DI_R  VD20  VD22	
							case 0x37://FE 37 00 80 06 80 08////TRUNC  VD6 VD8
							case 0x43://FE 43 00 80 02 80 04////ROUND  VD2 VD4							
							case 0x6D://FE 6D 00 80 1E 80 14////DI_I  VD30  VW20
							{
								temp2 = PLC_PROG_OLD[old1];//常数、变量标志
								old1++;
								if((temp2>>4)==4)//第一操作数为常数
								{
									temp5 = (PLC_PROG_OLD[old1]<<24) + (PLC_PROG_OLD[old1+1]<<16) + (PLC_PROG_OLD[old1+2]<<8) + PLC_PROG_OLD[old1+3];
									old1 +=4;
								}
								else if((temp2>>4)==0)//第一操作数为变量
								{
									temp5 = BYTE_ADDR_BY(old1);
									old1 += temp5>>24;
									temp5 &= 0xFFFF;
								}
								
								if((temp2&0x0F)==4)//第二操作数为常数
								{
									temp6 = (PLC_PROG_OLD[old1]<<24) + (PLC_PROG_OLD[old1+1]<<16) + (PLC_PROG_OLD[old1+2]<<8) + PLC_PROG_OLD[old1+3];
									old1 +=4;
								}
								else if((temp2&0x0F)==0)//第二操作数为变量
								{
									temp6 = BYTE_ADDR_BY(old1);
									old1 += temp6>>24;
									temp6 &= 0xFFFF;
								}
								
								PLC_PROG_TEMP[new2] = (temp0<<24) + (temp1<<16) + temp2;
								PLC_PROG_TEMP[new2+1] = temp5;
								PLC_PROG_TEMP[new2+2] = temp6;
								new2+=3;
								break;
							}
							
							case 0x8A://FE 8A 4C FE////DIAG_LED  254
							case 0x8B://FE 8B 0C 20 14////BGN_ITIME  MD20
							case 0x8E://FE 8E 4C 03////CLR_EVNT  3
							case 0x92://FE 92 0C 80 50////SET_RTCX  VB80 
							case 0x93://FE 93 0C 80 78////READ_RTCX  VB120 
							{
								temp2=PLC_PROG_OLD[old1];
								old1++;
								if(temp2==0x0C)
								{
									temp5 = BYTE_ADDR_BY(old1);
									old1 += temp5>>24;
									temp5=temp5&0xFFFF;
								}
								else if(temp2==0x4C)
								{
									temp5=PLC_PROG_OLD[old1];
									old1++;
								}
								PLC_PROG_TEMP[new2] = (temp0<<24) + (temp1<<16) + (temp2<<8);
								PLC_PROG_TEMP[new2+1] = temp5;
								new2+=2;
								break;
							}
						}
						break;
					}
				}
			}
			
			if(new2>=0x200)//达到512双字步，FLASH写入
			{
				STM32FLASH_Write(addr,(u16*)PLC_PROG_TEMP,0x400);
				addr+=0x800;
				new2-=0x200;
				if(new2>0)
				{
					for(temp4=0;temp4<new2;temp4++)
						PLC_PROG_TEMP[temp4] = PLC_PROG_TEMP[0x200+temp4];
				}
			}	
		}while((old1<length)&&(old1<0x4000));//END结束指令，结束转换
		if(old1<0x4000)
		{
	////	if(new2>0)
	//		{
			for(temp4=new2;temp4<0x200;temp4++)
				PLC_PROG_TEMP[temp4] = 0xFFFFFFFF; 
			STM32FLASH_Write(addr,(u16*)PLC_PROG_TEMP,0x400);
	//		}
		}
		
		PLC_Table();
		for(temp0=0x00;temp0<0x400;temp0++)
			IAPBuffer[temp0]=PLC_SYS1[temp0];
		IAPBuffer[0x2F0]=0xFF;
		STM32FLASH_Write((u32)PLC_SYS1,(u16*)IAPBuffer,0x200);
	}
}











