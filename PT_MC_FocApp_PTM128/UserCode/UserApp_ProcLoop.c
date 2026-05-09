/**
 ************************************************************************************************
 * @file    Project:bldc driver
 * @author  应用开发团队
 * @version V1.0.0
 * @date    2021/12/28
 * @brief
 ************************************************************************************************/
/*************************************************************************************************/
/*************************************************************************************************/
#include "UserApp_ProcLoop.h"
#include "PT32Y003x.h"
#include "PT32xx_FocLib.h"
#include "PTBldc_HwConfig.h"
#include "PTMC_MotoParam.h"
#include "PT_Bldc_AppConfig.h"
#include "UserApp_AdcSpeedSet.h"
#include "UserApp_PwmSpeedSet.h"
#include "motoBrd_RamMap.h"
/*************************************************************************************************/
/*************************************************************************************************/
/*************************************************************************************************/
void UserApp_CtrlMsg_Init(void) {
  mUserApp_CtrlMsg.mHwOvc_ErrCnt = 0;
  mUserApp_CtrlMsg.mMc_Stall_ErrCnt = 0;
  mUserApp_CtrlMsg.mOverCurrent_ErrCnt = 0;
  mUserApp_CtrlMsg.mOverVoltage_ErrCnt = 0;
  mUserApp_CtrlMsg.mPhraseLack_ErrCnt = 0;
  mUserApp_CtrlMsg.mUnderVoltage_ErrCnt = 0;
  mUserApp_CtrlMsg.RunStartCtrl.Err_Code = RunState_Normal;
  mUserApp_CtrlMsg.RunStartCtrl.mRunStart_TmrLmt = MC_FAULTRESTART_CNT_LIMIT;
}
/*************************************************************************************************/
/*************************************************************************************************/
/*************************************************************************************************/
void UserApp_Error_Reset(void) {
  mMainMoto.Moto_MsgInfo.MC_Fault_UserFlag = 0; //清除故障
  mUserApp_CtrlMsg.mHwOvc_ErrCnt = 0;
  mUserApp_CtrlMsg.mMc_Stall_ErrCnt = 0;
  mUserApp_CtrlMsg.mOverCurrent_ErrCnt = 0;
  mUserApp_CtrlMsg.mOverVoltage_ErrCnt = 0;
  mUserApp_CtrlMsg.mPhraseLack_ErrCnt = 0;
  mUserApp_CtrlMsg.mUnderVoltage_ErrCnt = 0;
  mUserApp_CtrlMsg.RunStartCtrl.Err_Code = RunState_Normal;
  mUserApp_CtrlMsg.RunStartCtrl.mRunStart_TmrLmt = MC_FAULTRESTART_CNT_LIMIT;
}
/*************************************************************************************************/
/*************************************************************************************************/
/*************************************************************************************************/
void UserApp_Reset_InitStart(void) {
  mMainMoto.Moto_MsgInfo.MC_Fault_UserFlag = 0; //清除故障
  mUserApp_CtrlMsg.RunStartCtrl.Err_Code = RunState_Normal;
}
/*************************************************************************************************/
/*************************************************************************************************/
/*************************************************************************************************/
/*************************************************************************************************/
/*************************************************************************************************/
int32_t outLp_SetRef = 0;
/*************************************************************************************************/
/*************************************************************************************************/
//应用代码演示说明：
//  电机运行中检测异常事件,如果出现任意一个异常事件，停机后延时5秒重启。
//  如果超过5次异常重启时间，必须重新上电或先发送停机命令，在启动电机运行
/*************************************************************************************************/
#ifdef HW_USED_PWMSPEED
int32_t Cur_Speed = 0;

// 定义怠速保持的转速，建议不要低于闭环最低转速
#define IDLE_SPEED_RPM 80
#endif

#ifdef DEBUG_WATCH
u32 Debug_SetSpeed = 0;       // 810 RPM 功率设置：
u32 Debug_OutSpeed = 0;

// 故障码锁存变量 - 用于调试观察
volatile uint16_t FaultCode_Latch = 0;   // 锁存最后一次故障码
volatile uint16_t FaultCode_History = 0; // 累积所有发生过的故障码


#endif

/*************************************************************************************************/
void PTMC_UserApp_ProcLoop(void)
{
#ifdef HW_USED_PWMSPEED
  // 记录电机是否运行过
  static uint8_t s_HasRunOnce = 0;

  int32_t current_Real_Speed = PtLib_Get_Valid_eSpeed(&mMainMoto);
  current_Real_Speed *= mMainMoto.mMotoRunCfg->bRun_Dir;
  current_Real_Speed /= MOTOR_POLES;

  // 防止反转时负数导致逻辑误判直接停机
  if (current_Real_Speed < 0)
  {
    current_Real_Speed = -current_Real_Speed;
  }

  Cur_Speed = MotoSet_RpmSpeed_FromPwm_PD6();

  if (Cur_Speed > 0) // 正常 PWM
  {
    s_HasRunOnce = 1; // 置位：电机运行
    outLp_SetRef = Cur_Speed;
  }
  else // 怠速/停机
  {
    if (s_HasRunOnce) // 电机运行则继续
    {
      if (current_Real_Speed > (IDLE_SPEED_RPM + 20))
      {
        outLp_SetRef = IDLE_SPEED_RPM; // 速度还很快，设定目标为 100，让电机主动减速（刹车）
      }
      else
      {
        outLp_SetRef = 0; // 安全范围停机
      }
    }
    else // 电机刚上电未运行
    {
      outLp_SetRef = 0; // 设置速度为 0
    }
  }
#endif
#ifdef HW_USED_ADCPD6_SPEED
  outLp_SetRef = MotoSet_RpmSpeed_FromADC_PD5();
#endif
#ifdef HW_USED_BTN_SPEED
  outLp_SetRef = BTN_PB1_Process();
#endif

#ifdef DEBUG_WATCH
  outLp_SetRef = Debug_SetSpeed;
  Debug_OutSpeed = PtLib_Get_Valid_eSpeed(&mMainMoto);
  Debug_OutSpeed *= mMainMoto.mMotoRunCfg->bRun_Dir;
  Debug_OutSpeed /= MOTOR_POLES;

// 添加速度校准系数 - 修正17 RPM偏差
// 校准系数 = 目标速度 / 实际速度 = 300 / 317 ≈ 0.946
//  Debug_OutSpeed = (Debug_OutSpeed * 946) / 1000;  // 校准系数
#endif

  switch (mUserApp_CtrlMsg.RunStartCtrl.MCApp_CtrlState)
  {
  case MCAPP_RS_IDEL: // APP-停止运行
    if ((outLp_SetRef > 0) &&
        (mUserApp_CtrlMsg.RunStartCtrl.Err_Code == RunState_Normal))
    {
      mMainMoto.InterBuff.speedRef_FromRem = outLp_SetRef;
      if (PtMoto_IsMotorRunning(&mMainMoto))
      {
        mUserApp_CtrlMsg.swCounter_Base2ms = 0;
        mUserApp_CtrlMsg.RunStartCtrl.MCApp_CtrlState = MCAPP_RS_RUN;
      }
    }
    else
      mMainMoto.InterBuff.speedRef_FromRem = 0; // 禁止启动运行
    break;
  case MCAPP_RS_RUN: // APP-启动运行
    if (PtMoto_IsMotorRunning(&mMainMoto))
    {
#ifdef DEBUG_WATCH
      FaultCode_Latch = mMainMoto.Moto_MsgInfo.MC_Fault_UserFlag;    // 锁存最后一次故障码
      FaultCode_History |= mMainMoto.Moto_MsgInfo.MC_Fault_UserFlag; // 累积所有发生过的故障码
#endif
      if (mMainMoto.Moto_MsgInfo.MC_Fault_UserFlag & MC_FAULT_OV)
      {
        mMainMoto.Moto_MsgInfo.MC_Fault_UserFlag &= ~MC_FAULT_OV;
        mUserApp_CtrlMsg.mOverVoltage_ErrCnt++;
        mUserApp_CtrlMsg.RunStartCtrl.Err_Code = RunState_OVP; //过压故障
        mMainMoto.InterBuff.speedRef_FromRem = 0;              //停机
        mUserApp_CtrlMsg.RunStartCtrl.MCApp_CtrlState =
            MCAPP_RS_RUNERR_WAIT_RST;
      } else if (mMainMoto.Moto_MsgInfo.MC_Fault_UserFlag & MC_FAULT_UV) {
        mMainMoto.Moto_MsgInfo.MC_Fault_UserFlag &= ~MC_FAULT_UV;
        mUserApp_CtrlMsg.mUnderVoltage_ErrCnt++;
        mUserApp_CtrlMsg.RunStartCtrl.Err_Code = RunState_UVP; //欠压停机
        mMainMoto.InterBuff.speedRef_FromRem = 0;              //停机
        mUserApp_CtrlMsg.RunStartCtrl.MCApp_CtrlState =
            MCAPP_RS_RUNERR_WAIT_RST;
      } else if (mMainMoto.Moto_MsgInfo.MC_Fault_UserFlag & MC_FAULT_HWIV) {
        mMainMoto.Moto_MsgInfo.MC_Fault_UserFlag &= ~MC_FAULT_HWIV;
        mUserApp_CtrlMsg.mHwOvc_ErrCnt++;
        mUserApp_CtrlMsg.RunStartCtrl.Err_Code = RunState_HWIP; //硬件过流
        mMainMoto.InterBuff.speedRef_FromRem = 0;               //停机
        mUserApp_CtrlMsg.RunStartCtrl.MCApp_CtrlState = MCAPP_RS_WAIT_RESTART;
      } else if (mMainMoto.Moto_MsgInfo.MC_Fault_UserFlag & MC_FAULT_STALL) {
        mMainMoto.Moto_MsgInfo.MC_Fault_UserFlag &= ~MC_FAULT_STALL;
        mUserApp_CtrlMsg.mMc_Stall_ErrCnt++;
        mUserApp_CtrlMsg.RunStartCtrl.Err_Code =
            RunState_NoLoad;                      //转速异常：空转或堵转异常
        mMainMoto.InterBuff.speedRef_FromRem = 0; //停机
        mUserApp_CtrlMsg.RunStartCtrl.MCApp_CtrlState = MCAPP_RS_WAIT_RESTART;
      } else if (mMainMoto.Moto_MsgInfo.MC_Fault_UserFlag & MC_FAULT_PHLACK) {
        mMainMoto.Moto_MsgInfo.MC_Fault_UserFlag &= ~MC_FAULT_PHLACK;
        mUserApp_CtrlMsg.mPhraseLack_ErrCnt++;
        mUserApp_CtrlMsg.RunStartCtrl.Err_Code = RunState_LPP; //缺相异常
        mMainMoto.InterBuff.speedRef_FromRem = 0;              //停机
        mUserApp_CtrlMsg.RunStartCtrl.MCApp_CtrlState = MCAPP_RS_WAIT_RESTART;
      } else if (mMainMoto.Moto_MsgInfo.MC_Fault_UserFlag & MC_FAULT_IV) {
        mMainMoto.Moto_MsgInfo.MC_Fault_UserFlag &= ~MC_FAULT_IV;
        mUserApp_CtrlMsg.mOverCurrent_ErrCnt++;
        mUserApp_CtrlMsg.RunStartCtrl.Err_Code = RunState_OIP; //软件过流异常
        mMainMoto.InterBuff.speedRef_FromRem = 0;              //停机
        mUserApp_CtrlMsg.RunStartCtrl.MCApp_CtrlState = MCAPP_RS_WAIT_RESTART;
      } else {
        mMainMoto.InterBuff.speedRef_FromRem = outLp_SetRef; //实时更新设定转速
      }
    } else { //已关机
      mMainMoto.InterBuff.speedRef_FromRem = 0;
      mUserApp_CtrlMsg.RunStartCtrl.MCApp_CtrlState = MCAPP_RS_IDEL;
    }
    break;
  case MCAPP_RS_WAIT_RESTART: // APP-停机延时，准备一次重启
    mMainMoto.InterBuff.speedRef_FromRem = 0;

    if ((mUserApp_CtrlMsg.mHwOvc_ErrCnt > 4) ||
        (mUserApp_CtrlMsg.mMc_Stall_ErrCnt > 4) ||
        (mUserApp_CtrlMsg.mPhraseLack_ErrCnt > 4) ||
        (mUserApp_CtrlMsg.mOverCurrent_ErrCnt > 4)) {
      mUserApp_CtrlMsg.swCounter_Base2ms = 0;
      mUserApp_CtrlMsg.RunStartCtrl.MCApp_CtrlState = MCAPP_RS_RUNERR_WAIT_RST;
    } else {
      mUserApp_CtrlMsg.swCounter_Base2ms++;
      if (mUserApp_CtrlMsg.swCounter_Base2ms > 1500) //停机间隔
      {
        mUserApp_CtrlMsg.swCounter_Base2ms = 0;
        UserApp_Reset_InitStart();
        mUserApp_CtrlMsg.RunStartCtrl.MCApp_CtrlState = MCAPP_RS_IDEL;
      }
    }
    break;
  case MCAPP_RS_RUNERR_WAIT_RST: // APP-停止运行 --
                                 // 禁止重启，等待复位或停机命令生效(0~0.5V)后完成
    if (outLp_SetRef == 0) //等待关机命令
    {
      UserApp_Error_Reset();
      mUserApp_CtrlMsg.RunStartCtrl.MCApp_CtrlState = MCAPP_RS_IDEL;
    }
    break;
  default:
    break;
  }
}
/*************************************************************************************************/
/*************************************************************************************************/
/*************************************************************************************************/
/*************************************************************************************************/
/*************************************************************************************************/
/*************************************************************************************************/
