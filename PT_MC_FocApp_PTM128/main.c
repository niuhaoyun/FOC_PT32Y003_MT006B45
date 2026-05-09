/**
 ****************************************************************************************************************************
 * @file    Project/PT32x031_StdPeriph_Templates/main.c
 * @author  应用开发团队
 * @version V1.0.0
 * @date    2020/04/28
 * @brief   Main 主函数
 ****************************************************************************************************************************
 * @attention
 *
 *
 ****************************************************************************************************************************
 */
#include "main.h"
#include "PT32Y003x_MotoBsp.h"
#include "PT32xx_FocLib.h"
#include "PTBldc_HwConfig.h"
#include "PT_Bldc_AppConfig.h"
#include "UserApp_AdcSpeedSet.h"
#include "UserApp_FgOutCtrl.h"
#include "UserApp_ProcLoop.h"
#include "UserApp_PwmSpeedSet.h"
#include "motoBrd_RamMap.h"
/*****************************************************************************************************************************/
/*****************************************************************************************************************************/
#ifdef MOTOPARAM_USED_INTER_FLASH
#include "MotoFlash_Param.h"
#endif
/*****************************************************************************************************************************/
/*****************************************************************************************************************************/
uint16_t u16_MainTask_Cnt;
uint8_t u8_1ms_Task_FLAG, u8_10ms_Task_FLAG;
uint16_t ADCDMA_ScanValue[8];

/*****************************************************************************************************************************/
// void TryRestartMoto(void)
//{
//			if(mMainMoto.mMotoRunCfg->bState > STATE_STOP_IDEL)
////判断电机是否正在运行
//			{//先停机，在重新启动电机(如果PWM设置速度信号还在)
//				mMainMoto.mMotoCfg->bMoto_ReStartUp_Interval =
// 500;
////1000 * 2 = 2000毫秒启动间隔
/// PtMoto_StopRun(&mMainMoto);
//				mMainMoto.InterBuff.speedRef_Calculate = 0;
//				mMainMoto.mMotoCfg->mBreakStop_TLimit =
// BREAK_STOP_TLIMIT;
// mMainMoto.runTime_Monitor.StartUP_CtrlFlag = 0x00;
//			}
//			else
//			{
//				mMainMoto.mMotoCfg->mBreakStop_TLimit =
//(BREAK_STOP_TLIMIT >> 3);
// mMainMoto.mMotoCfg->bMoto_ReStartUp_Interval = 100;
////100 * 2 = 200毫秒启动间隔
//			}
//}
/*****************************************************************************************************************************/
// 电机运行方向检测
/*****************************************************************************************************************************/
// void Read_PC7AS_DiRSet(void)
//{
//	static uint8_t pressCnt = 0;
//	static uint8_t ToutCnt = 0;
//
//	if((GPIOB->DR & 0x20) != 0)
//		pressCnt++;
//	ToutCnt++;
//	if(ToutCnt > 20)
//	{
//		if(pressCnt > 18)
//		{
//			if(mMainMoto.InterBuff.remCmd == 0)
//			{
//				TryRestartMoto();
//				mMainMoto.InterBuff.remCmd = 1;
//			}
//		}
//		else if(pressCnt < 3)
//		{
//			if(mMainMoto.InterBuff.remCmd == 1)
//			{
//				TryRestartMoto();
//				mMainMoto.InterBuff.remCmd = 0;
//			}
//		}
//		ToutCnt = 0;
//		pressCnt = 0;
//
//	}
//}
/****************************************************************************************************************************/
// 复位控制代码，必须使用
/****************************************************************************************************************************/
void NRST_PB0_SetZero(void)
{
  GPIO_InitTypeDef GPIO_InitStructure;
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OutPP;
  GPIO_InitStructure.GPIO_Pull = GPIO_Pull_NoPull;
  GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0; // nRST -- PB0
  GPIO_Init(GPIOB, &GPIO_InitStructure);
  GPIO_DigitalRemapConfig(AFIOB, GPIO_Pin_0, AFIO_AF_1, ENABLE); // PD5 TX0
  GPIOB->MASKL[0x01] = 0;
  PWR->PVDR = 0x07; // LVD-2.5V复位
}
/****************************************************************************************************************************/
/****************************************************************************************************************************/
#ifdef UART_USEAS_OSCROPE
void UartRecCommand(uint8_t cmd, int32_t cmdData)
{
  uint8_t StartUpCtrl;
  int32_t TargetSpeed = cmdData & 0x00FFFFFF;
  if (cmdData & 0x800000)
    TargetSpeed |= 0xFF000000;
  StartUpCtrl = (uint8_t)(cmdData >> 24);
  if (cmd == 1)
  {
    if (StartUpCtrl & 0x01)
      motorParm.mMotoRunCfg.InterRunTimeCtrl |= 0x0100;
    else
      motorParm.mMotoRunCfg.InterRunTimeCtrl &= 0xFEFF;
    if (StartUpCtrl & 0x02)
      motorParm.mMotoRunCfg.InterRunTimeCtrl |= 0x0400;
    else
      motorParm.mMotoRunCfg.InterRunTimeCtrl &= 0xFBFF;
    if (StartUpCtrl & 0x04)
      motorParm.mMotoCfg.bMoto_StartUp_Cfg |= 0x1000;
    else
      motorParm.mMotoCfg.bMoto_StartUp_Cfg &= 0xEFFF;
    if (StartUpCtrl & 0x08)
      motorParm.mMotoCfg.bRunTimeStat_Enable |= MC_STARTUPDETECT_EN;
    else
      motorParm.mMotoCfg.bRunTimeStat_Enable &= ~MC_STARTUPDETECT_EN;
    if (StartUpCtrl & 0x10)
      motorParm.mMotoCfg.bRunTimeStat_Enable |= MC_SHUNFENDECT_EN;
    else
      motorParm.mMotoCfg.bRunTimeStat_Enable &= ~MC_SHUNFENDECT_EN;
    if (StartUpCtrl & 0x20)
      motorParm.mMotoCfg.bRunTimeStat_Enable |= MC_NIFENGDECT_EN;
    else
      motorParm.mMotoCfg.bRunTimeStat_Enable &= ~MC_NIFENGDECT_EN;
    if (TargetSpeed > 0)
    {
      mMainMoto.InterBuff.speedRef_FromRem = TargetSpeed;
      mMainMoto.InterBuff.remCmd = 1;
    }
    else
    {
      mMainMoto.InterBuff.speedRef_FromRem = -TargetSpeed;
      mMainMoto.InterBuff.remCmd = 0;
    }
  }
  else if (cmd == 7)
  {
    mMainMoto.InterBuff.speedRef_FromRem = 0;
  }
}
/****************************************************************************************************************************/
void UartRecPacketData(uint16_t addr, int32_t data, uint8_t Ctrl)
{
  uint16_t *pDstPtr = (uint16_t *)&(motorParm.mMotoCfg.Min_MotoSpeed);
  if (addr > 0xFF)
    return;
  if (addr < 1)
    return;
  if (Ctrl == 0xFF)
  {
    UartRecCommand(addr, data);
  }
  else
  {
    addr--;
    pDstPtr += addr;
    if (addr < 4)
    {
      *pDstPtr++ = data;
      data >>= 16;
    }
    *pDstPtr++ = data;
    motorParm.mMotoCfg.PkgFlash_Ctrl = 0x123456;
    if (Ctrl == 0xFE)
    {
    }
    else
    {
    }
  }
}
#else
void UartRecPacketData(uint16_t addr, int32_t data, uint8_t Ctrl) {}
#endif
/****************************************************************************************************************************/
/****************************************************************************************************************************
 *Function:			main
 *Description:
 *Input:					无
 *Return:				无
 ****************************************************************************************************************************/
int main(void)
{
  uint16_t byteLen;
  byteLen = sizeof(PTMC_CONFIG_PKG);
  PTMC_BldcHw_Init();
  UserApp_CtrlMsg_Init();
  PtLib_InitMoto(&mMainMoto, &(motorParm.mMotoCfg), &motorParm.mMotoRunCfg);
#ifdef MOTOPARAM_USED_INTER_FLASH
  motorParm.mMotoCfg.PkgFlash_Ctrl = 0x89ABCDEF;
  byteLen = mMotoBrd_LoadFlashParam((uint32_t *)&(motorParm.mMotoCfg), 0x6789);
  //	byteLen = 0;
  if (byteLen == 0)
  {
    mMotoBrd_SetDefParam();
    mMotoBrd_RamInit();
    byteLen = sizeof(PTMC_CONFIG_PKG);
    motorParm.mMotoCfg.PkgFlash_Ctrl = 0x12345678;
    mMotoBrd_SaveFlashParam((uint32_t *)&(motorParm.mMotoCfg), byteLen, 0xFEDC);
  }
  else
  {
    mMotoBrd_RamInit();
  }
#else
  mMotoBrd_SetDefParam();
  mMotoBrd_RamInit();
#endif
  mMotoLib_CbFunc_Init();
  PtMoto_State_Init(&mMainMoto);
  //  Enable_BKI_Protected();

#ifdef UART_USEAS_OSCROPE
  UartOscrope_SetDefault();
#endif
  /*使能PWM计数器*/
  PWM_Cmd(TIM1, ENABLE);
  /*****************************************************************************************************************************/
  /*****************************************************************************************************************************/
  // 上电延时:
  // 由于SWD端口切换为串口通信,为下次SWD重新连接预留一小段时间(预留1秒的时间窗口，用于连接SWD调试工具)
  /*****************************************************************************************************************************/
  /*****************************************************************************************************************************/
  /*****************************************************************************************************************************/
  u16_MainTask_Cnt = 500;
  while (u16_MainTask_Cnt > 0)
  {
    if (timeTick2ms_Flag & 0x01)
    {
      timeTick2ms_Flag &= 0xFFFE;
      u16_MainTask_Cnt--;
    }
  }
/*****************************************************************************************************************************/
// 使用PTM1280芯片的串口
//  PD5/PD6,IC内部与SWD烧写端口公用。使能了这个串口将导致SWD断开。需要复位引脚配合才可以重新烧写。请参考开发板使用手册
/*****************************************************************************************************************************/
//		UART_Config();
#ifdef HW_USED_PWMSPEED
  /*****************************************************************************************************************************/
  // PWM输入为PD5:
  // IC内部与SWCLK连接。使能了PWM调速，调速信号会与SWCLK相互干扰，请断开SWD后测试
  /*****************************************************************************************************************************/
  TIMER3_Mode_Config();
  SpeedCap_GPIO_Config();
#endif
#ifdef FG_OUTPUT_ENABLE
  FG_PIN_Init();
  App_FgOut_Init();
#endif
  /*****************************************************************************************************************************/
  // 上电延时一小段时间，FLASH读写速度配置为3,不能更改，FOC计算时间都是基于这个参数
  /*****************************************************************************************************************************/
  IMMC->CR = 0xADEB0030; // 0xADEB0020：Flash配置为2个等待时钟      0xADEB0050：Flash配置为5个等待时钟   0xADEB0030：Flash配置为3个等待时钟
  /*****************************************************************************************************************************/
  // 上电延时一小段时间，复位引脚配置固定输出0模式，同时LVD复位配置为2.5V
  //  量产模式下：必须调用复位脚控制代码,NRST_PB0_SetZero
  //   调试模式下，可以临时关闭。方便调试
  /*****************************************************************************************************************************/
  NRST_PB0_SetZero();
  /*****************************************************************************************************************************/
  mMainMoto.InterBuff.remCmd = 1; // 用于改变方向
  /*****************************************************************************************************************************/
  /*****************************************************************************************************************************/
  while (1)
  {
    if (timeTick2ms_Flag & 0x01)
    {
      timeTick2ms_Flag &= 0xFFFE;
      /*****************************************************************************************************************************/
      // IO电平设定电机运行方向
      //				Read_PC7AS_DiRSet();
      /*****************************************************************************************************************************/
      PtMoto_RunTime_Manager(&mMainMoto); // 后台运行状态机
/*****************************************************************************************************************************/
/*****************************************************************************************************************************/
/*****************************************************************************************************************************/
#ifdef HW_USED_433DECODE
      if (Scan_RF433_DecBuffer())
      {
        //		RF433_Command_Process();
      }
#endif
/*****************************************************************************************************************************/
#ifdef HW_USED_ADCPD6_SPEED
      MotoSet_RpmSpeed_FromADC_PD6();
#endif
/*****************************************************************************************************************************/
#ifdef UART_USEFOR_DEBUG
      Uart_TxDebug_Data();
      Uart_RxData_Proc();
#endif
/*****************************************************************************************************************************/
#ifdef MOTOPARAM_USED_INTER_FLASH
////				if(PtMoto_IsMotorRunning(&mMainMoto) == false)
////				{
////					byteLen = sizeof(PTMC_CONFIG_PKG);
////					motorParm.mMotoCfg.PkgFlash_Ctrl <<= 8;
////					motorParm.mMotoCfg.PkgFlash_Ctrl |=
/// 0x78; / if(mMotoBrd_SaveFlashParam((uint32_t
///*)&(motorParm.mMotoCfg),byteLen,0xFEDC)) / { /
/// mMotoBrd_RamInit(); /					} /
/// motorParm.mMotoCfg.PkgFlash_Ctrl = 0x11223344; / }
#endif
      /*****************************************************************************************************************************/
      PTMC_UserApp_ProcLoop(); // 应用代码控制
      /*****************************************************************************************************************************/
      /*****************************************************************************************************************************/
      MotoSpeed_GetSpeedRef_FromRem();
/*****************************************************************************************************************************/
#ifdef FG_OUTPUT_ENABLE
      App_FgOut_Updata();
#endif
    } // END of Tms 2ms
    /*****************************************************************************************************************************/
  } // END of While(1)
}
/*****************************************************************************************************************************/
/*****************************************************************************************************************************/
#ifdef USE_FULL_ASSERT
void assert_failed(uint8_t *file, u32 line)
{
  while (1)
  {
  }
}
#endif
/*****************************************************************************************************************************/
/*****************************************************************************************************************************/
/*****************************************************************************************************************************/
/*****************************************************************************************************************************/
/************************ (C) COPYRIGHT PENGPAI Microelectronics *****END OF
 * FILE****/
/*****************************************************************************************************************************/
/*****************************************************************************************************************************/
/*****************************************************************************************************************************/
/*****************************************************************************************************************************/
