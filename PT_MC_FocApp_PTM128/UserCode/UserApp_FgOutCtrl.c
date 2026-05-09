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
#include "UserApp_FgOutCtrl.h"
#include "PT32Y003x.h"
#include "PT32xx_FocLib.h"
#include "PTBldc_HwConfig.h"
#include "PTMC_MotoParam.h"
#include "PT_Bldc_AppConfig.h"
#include "motoBrd_RamMap.h"
/*************************************************************************************************/
/*************************************************************************************************/
#ifdef FG_OUTPUT_ENABLE
/*************************************************************************************************/
/*************************************************************************************************/
// FG输出频率 = 电机机械转速 / 30.0f （赫兹）   机械转速 = FG输出频率 * 30
/*************************************************************************************************/
// eRPM转周期值计算系数  -- 以PWM周期为时间基准 (2个PWM计算周期)
#define FG_CALC_FREQ PWM_FREQ_HZ / 2 * 2

#define FGPERIOD_TO_RPM 30.0f
#define PERIOD_BASE_SEC Q15(1.0f / (MOTOR_POLES * FGPERIOD_TO_RPM))
/*************************************************************************************************/
/*************************************************************************************************/
FG_OUTPUT_FMT mFg_OutPut_Ctrl;
/****************************************************************************************************************************
 *Function:	FG_PIN_Init()
 *Description:	FG引脚工作模式
 *Input:		  无
 *Return:		无
 ****************************************************************************************************************************/
void FG_PIN_Init(void) {
  GPIO_InitTypeDef GPIO_InitStructure;
  GPIO_InitStructure.GPIO_Pull = GPIO_Pull_NoPull;

//  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_In;
//  GPIO_InitStructure.GPIO_Pin = GPIO_Pin_7; // PC7
//  GPIO_Init(GPIOC, &GPIO_InitStructure);
//  GPIO_DigitalRemapConfig(AFIOC, GPIO_Pin_7, AFIO_AF_1,ENABLE); // SWDIO(PC7)设置为IO输入模式

  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OutPP;
  GPIO_InitStructure.GPIO_Pin = GPIO_Pin_5;  // 修改：从GPIO_Pin_6改为GPIO_Pin_5
  GPIO_Init(GPIOD, &GPIO_InitStructure);
  GPIOD->MASKL[0x20] = 0;  // 修改：从0x40改为0x20 (对应PD5的位掩码)
}
/*************************************************************************************************/
/*************************************************************************************************/
void App_FgOut_Init(void) {
  mFg_OutPut_Ctrl.FgPeriod_Flt_acc = 10000 * 32767;
  mFg_OutPut_Ctrl.FgPeriod_Flt_out = 10000;
  mFg_OutPut_Ctrl.FG_Output_Period = 10000;
  mFg_OutPut_Ctrl.FG_Output_Counter = 0;
  mFg_OutPut_Ctrl.FG_Calc_Coef = PERIOD_BASE_SEC;
}
/*************************************************************************************************/
/*************************************************************************************************/
/*************************************************************************************************/
/*************************************************************************************************/
void App_FgOut_Updata(void) {
  uint32_t temp;
  if (PtMoto_IsMotorRunning(&mMainMoto)) {
    temp = PtLib_Get_Valid_eSpeed(&mMainMoto);
    temp *= mMainMoto.mMotoRunCfg->bRun_Dir;

    if (temp > CLOSELOOP_MAX_eRPM_SPEED)
      temp = CLOSELOOP_MAX_eRPM_SPEED;
    temp *= mFg_OutPut_Ctrl.FG_Calc_Coef;
    temp = (temp + 16384) >> 15;  // 四舍五入：加上32768/2后再右移
    if (temp < 2) {
      temp = 10000;
      mFg_OutPut_Ctrl.FgPeriod_Flt_acc = (temp << 15);
      mFg_OutPut_Ctrl.FgPeriod_Flt_out = temp;
    } else
      temp = (FG_CALC_FREQ / temp);
    if (temp > 10000) {
      temp = 10000;
      mFg_OutPut_Ctrl.FgPeriod_Flt_acc = (temp << 15);
      mFg_OutPut_Ctrl.FgPeriod_Flt_out = temp;
    } else {
      temp = (temp - mFg_OutPut_Ctrl.FgPeriod_Flt_out);
      temp *= 512;
      mFg_OutPut_Ctrl.FgPeriod_Flt_acc += temp;
      mFg_OutPut_Ctrl.FgPeriod_Flt_out =
          (int16_t)(mFg_OutPut_Ctrl.FgPeriod_Flt_acc >> 15);
    }
  } else {
    temp = 10000;
    mFg_OutPut_Ctrl.FgPeriod_Flt_acc = (temp << 15);
    mFg_OutPut_Ctrl.FgPeriod_Flt_out = temp;
  }
  mFg_OutPut_Ctrl.FG_Output_Period = mFg_OutPut_Ctrl.FgPeriod_Flt_out;
}
/*************************************************************************************************/
/*************************************************************************************************/
#endif
/*************************************************************************************************/
/*************************************************************************************************/
/*************************************************************************************************/
/*************************************************************************************************/
