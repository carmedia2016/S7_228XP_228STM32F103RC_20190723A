/*
20190723A  通过宏定义，快速切换224XP/226 (50586)

20190407C  指令编码重新组合()
20190407B  (50586)
20190407A  继续指令转换，暂不实现功能，执行时跳过不出错(49862)
20190406B  继续指令转换，暂不实现功能(48246)
20190406A  部分指令转换，暂不实现功能(46726)
20190403A  列出所有指令，暂不实现功能;支持立即触点线圈指令的监视(46622)

20181231B  增加程序已转换标识，不必每次上电都转换，减少不必要的flash寿命损耗(46210)
20181231A  完善掉电保持功能(45730)
20181230E  完善掉电保持功能(45386)
20181230D  支持输入滤波器功能(45342)
20181230C  将指令使能记忆的清除放置在PLC_Run()函数外,否则当PLC由RUN切换到STOP后清除无法执行，程序监控不到跳过的效果(45210);
20181230B  增加Run/Stop切换开关(45206)
20181230A  初步实现掉电保持功能(45114) 
20181228A  实现PLC清除功能，包括程序块、数据块、系统块(44770)
20181227C  实现步进状态转移指令LSCR/SCR/SCRE的转换与解释(44374)
20181227B  实现2/3级密码保护功能(43718)
20181226B  密码验证
20181226A  正确监控S(SET)R(RST)指令(43050)
20181225F  break缺少使FOR循环等指令步号确定时出错(42866)
20181225E  
20181225D  FOR-NEXT循环指令正确监控(42782)
20181225C  呼叫子程序CALL指令正确监控(42306)
20181225B  实现FOR-NEXT循环指令的解释(42190)
20181225A  指令的提取由指针改为数组(41306)
20181224F  列出LSCR步装载跳过模式的解释程序，FOR-NEXT、LSCR-SCRT-SCRE指令待完成(38730)
20181224E  解决程序状态监控跳转指令中跳过指令仍然显示的问题(38150)
20181224D  解决程序状态监控跳过指令检验码异常问题(38150)
20181224C  解决ANDB>=指令异常(37966)_
20181224B  解决跳转指令监控显示异常的问题(37974)
20181223D  初步实现跳转指令、调用子程序指令(36798)
20181223C  程序转换结束由长度PLC_PROG_OLD[0x23]确定,而不是END指令(36322)
20181223A  完善PLC数据软元件，增加跳转编号、子程序编号、中断编号(36214)
20181222D  PLC执行程序增加MC_BIT变量，以便于以后SCR状态指令的实现(36174)
20181222C  启用芯片ID保护,防止底层HEX读出(35782)
20181222B  初始化操作合并在PLC_Init()函数(35486)
20181222A  缩短串口发送字节间隔，提高通讯响应速度
20181221E  解决监控时第二操作数显示值不正常的问题
20181221D  解决SM0.1异常的问题(35438)
20181221C  解决多步(每步32bit双字)指令监控异常的问题
20181221B  正确监控比较接点指令
20181221A  支持数据块的下载与上传
20181220D  支持系统块的下载与上传
20181220C  支持程序上传
20181219B  初步支持程序状态监控
	
20181218F  程序状态监控能通讯，但显示不正确 
20181218D  下载程序块通过

20181217D  支持定时器T、计数器C的监视
20181217C  支持奇数字节长度的软元件监视
20181214A
20181213A  通讯连接成功(17488)
20181212A  增加必要的定时器、串口、输入输出等相关代码(19000)
20181210A  PLC增加volatile属性(16804)


20170616C  优化GET_U16_FROM 
20170611A  实现NOP空操作指令的转化及解释
20170610A  实现SWAP字元件高低字节交换指令的转化及解释
20170605A  实现LDB/LDW/LDD/ANDB/ANDW/ANDD/ORB/ORW/ORD/=/<>/</>/<=/>=/
		   优化对于MOV_B/MOV_W/MOV_DW指令的转化
20170604C  优化对于MOV_DW指令的解释 三步改为两步
20170604B  实现SM0.0 SM0.1 SM0.4 SM0.5 SM0.6的功能
20170604A  实现对于TONR TOF指令的转化及解释 
20170602A  实现对于TON指令的转化及解释 
20170601A  列出TON TONR TOF指令 
20170531B  完善对于CTD指令的转化及解释 
20170531A  实现对于CTU  CTD  CTUD  指令的转化及解释 
20170530A  完善对于SET_BIT  RST_BIT指令的解释,整双字、整字、整字节清除或置位，提高位数较多时指令执行效率
20170529A  实现对于SET_BIT  RST_BIT指令的转化及解释、未完善
20170528B  实现对于INV_B  INV_W  INV_DW  指令的转化及解释 
20170528A  实现对于SHL_B  SHL_W  SHL_DW  SHR_B  SHR_W  SHR_DW  ROL_B  ROL_W  ROL_DW  ROR_B  ROR_W  ROR_DW指令的转化及解释 
20170527A  实现对于INC_B  INC_W  INC_DW  DEC_B  DEC_W  DEC_DW指令的转化及解释
20170526B  实现对于MOV_B  MOV_W  MOV_DW指令的解释
20170526A  实现对于MOV_B  MOV_W  MOV_DW指令的转化
		   MOV_B、MOV_W、MOV_DW指令为两步，第二步为源操作数、第一步低十六位为目标操作数  






//将CODE_PC、STEP1、ACC_BIT、MPS_BIT等与解释PLC代码相关的变量，定义为局部变量，
//大大缩短PLC指令的执行时间
*/


#include "public.h"	
//#include "timer.h"
#include "port.h"
//#include "uart.h"
#include "uart_process.h"
#include "about_plc_run.h"


//函数名称：main
//函数功能：主函数
int main(void)
{
	u16 i;
	System_Init();//系统初始化：包括复位、配置向量表、系统时钟初始化	
	Interrupt_Group();//中断分组配置
	
	PLC_Init();//PLC初始化	
	while(1)
	{
		Cycle++;
		if(Cycle&0x01)
			PLC_BIT_ON(SM0_6);
		else// if((Cycle&0x01)==0)
			PLC_BIT_OFF(SM0_6);
		PLC_BYTE(SM0)=(PLC_BYTE(SM0)&0xCF)|(SM04_SM05&0x30);//0b11001111  0b00xx0000
////		PLCData.DWORD[0x40]=PLCData.W.ENABLE.DWORD[0];
		
		PLC_Input();//输入采样	//6519-4471=2048
		UartProcess();//串口通讯处理
		for(i=0;i<0x100;i++)
			PLCData.W.ENABLE.DWORD[i]=0;//清除上一扫描周期指令使能记忆
		if(PlcStatus==1)
		{
			if(PlcStatusLast==0)
			{
				PLC_BYTE(SM0)=0x03;//SM0.0=1//SM0.1=1
				PlcScanCount=1;
				PLC_WORD(SM22)=0;
				PLC_WORD(SM24)=0;
				PLC_WORD(SM26)=0;
			}	
			else 
			{
				if(PlcScanCount==1)
				{
					PlcScanCount++;
					MOV_U16_TO(PlcScanTime,SM24);
					MOV_U16_TO(PlcScanTime,SM26);
				}
				else//if(PlcScanCount>1)
				{
					if(GET_U16_FROM(SM24)>PlcScanTime)
						MOV_U16_TO(PlcScanTime,SM24);//最短扫描时间
					else if(GET_U16_FROM(SM26)<PlcScanTime)
						MOV_U16_TO(PlcScanTime,SM26);//最长扫描时间
				}
				MOV_U16_TO(PlcScanTime,SM22);//上次扫描时间
			}
			PLC_Run();
		}
		for(i=0;i<8;i++)
		{
			PLCData.W.S_LAST_LAST[i]=PLCData.W.S_LAST[i];
			PLCData.W.S_LAST[i]=PLCData.W.BIT.DWORD[0x18+i];
		}
		PlcStatusLast=PlcStatus;
		if(GPIOB_IDR&(1<<2))//PB2----RUNSWITCH
		{
		//	if(PlcStatus==1)
				StopSwitchCycle=0;
			if(RunSwitchCycle<5)
			{
				RunSwitchCycle++;
				if(RunSwitchCycle>=5)
					PlcStatus=1;//程序重新检查，准备进入RUN模式
			}
		}	
		else//if(!(GPIOB_IDR&(1<<2)))//PB2--RUNSWITCH
		{
		//	if(PlcStatus!=1)
				RunSwitchCycle=0;
			if(StopSwitchCycle<5)
			{
				StopSwitchCycle++;
				if(StopSwitchCycle>=5)
					PlcStatus=0;//进入STOP
			}
		}
		PLC_Output();//输出刷新
#ifdef LVTest
			PLC_E2promSave();
#endif		
		PLC_BYTE(SM0)&=0xFC;//&=2#11111100//SM0.1=0
		PLC_BYTE(SM0)|=0x01;//|=2#00000001//SM0.0=1	
	}
}




