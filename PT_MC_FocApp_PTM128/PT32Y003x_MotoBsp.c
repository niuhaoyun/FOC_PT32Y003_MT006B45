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
#include "PT32Y003x.h"
#include "PT32xx_FocLib.h"
#include "PTBldc_HwConfig.h"
#include "PTMC_MotoParam.h"
#include "PT_Bldc_AppConfig.h"
#include "motoBrd_RamMap.h"
/*************************************************************************************************/
/*************************************************************************************************/
/*************************************************************************************************/
/*************************************************************************************************/
#ifdef UART_USEAS_OSCROPE
void SetUart_FullEmpInterrupt_Enable(void) {
#ifdef UART_DBGPORT_UART0
  UART0->IE |= UART_IT_TXEI; // ENABLE fifo empty interrupt
#endif

#ifdef UART_DBG_SWD_UART1
  UART1->IE |= UART_IT_TXEI; // ENABLE fifo empty interrupt
#endif
}
/*************************************************************************************************/
/*************************************************************************************************/
#ifdef UART_DBGPORT_UART0
uint8_t PtUartPro_Tx_OscopePkgDat(UART_TX_PACKET *pTxDataReg,
                                  uint8_t *pTxIndex) {
  uint8_t txDindex = *pTxIndex;
  if (pTxDataReg->FMT.Header >= 0xF0) {
    while (txDindex < 8) {
      if ((UART0->SR & UART_FLAG_TXF) == 0) {
        UART0->DR = pTxDataReg->txBuffer[txDindex++];
        if (txDindex > 7) {
          pTxDataReg->FMT.Header = 0;
          *pTxIndex = 0;
          break;
        }
      } else {
        *pTxIndex = txDindex;
        break;
      }
    }
  } else
    *pTxIndex = 0;
  return 0;
}
#endif
/*************************************************************************************************/
#ifdef UART_DBG_SWD_UART1
uint8_t PtUartPro_Tx_OscopePkgDat(UART_TX_PACKET *pTxDataReg,
                                  uint8_t *pTxIndex) {
  uint8_t txDindex = *pTxIndex;
  if (pTxDataReg->FMT.Header >= 0xF0) {
    while (txDindex < 8) {
      if ((UART1->SR & UART_FLAG_TXF) == 0) {
        UART1->DR = pTxDataReg->txBuffer[txDindex++];
        if (txDindex > 7) {
          pTxDataReg->FMT.Header = 0;
          *pTxIndex = 0;
          break;
        }
      } else {
        *pTxIndex = txDindex;
        break;
      }
    }
  } else
    *pTxIndex = 0;
  return 0;
}
#endif

#endif
/*************************************************************************************************/
/*************************************************************************************************/
/*************************************************************************************************/
/*************************************************************************************************/
/**************************************************************************************************
 *Function:		Pt32x030_ReadAdcCur_RawData
 *Description:	ADC采样函数
 **************************************************************************************************/
/*************************************************************************************************/
/*************************************************************************************************/
/*************************************************************************************************/
//__attribute__((section("RAMCODE"))) void ReadAdcCur_RawData(void * pParam)
void ReadAdcCur_RawData(void *pParam) {
  uint32_t tReg;
  IN_PARAM *pInParam;
  MOTO_INSTANCE *pMoto = (MOTO_INSTANCE *)pParam;
  pInParam = &(pMoto->InterBuff.pInParam);
  //	ADC->CR1 |= ADC_CR1_SOC;
  //	while((ADC->SR & ADC_FLAG_EOS) == 0){};
  pInParam->current_Ia = (ADC->SCHDR0 >> 1);
  pInParam->current_Ib = (ADC->SCHDR1 >> 1);
  pInParam->current_Ic = (ADC->SCHDR2 >> 1);
  //	pInParam->speed_Vref  = (ADC->SCHDR3 >> 1);
  pInParam->vBus_Val = (ADC->SCHDR3 >> 1);
  pInParam->SampleCounter++;
}
/*************************************************************************************************/
/*************************************************************************************************/
/**************************************************************************************************
 *Function:		Pt32x030_Moto_SetPwfDutyRef
 *Description:	设置电机不同工作状态下，最大的输出PWM占空比值
 **************************************************************************************************/
/*************************************************************************************************/
/*************************************************************************************************/
/*************************************************************************************************/
/**************************************************************************************************
 *Function:		Pt32x030_SetPwmOutput
 *Description:	PWM输出更新
 **************************************************************************************************/
/*************************************************************************************************/
/*************************************************************************************************/
/**************************************************************************************************
 *Function:		PWM1_BKP_CallBack
 *Description:	刹车中断函数
 **************************************************************************************************/
/*************************************************************************************************/
void PWM1_BKP_CallBack(void) {}
/*************************************************************************************************/
/*************************************************************************************************/
int16_t PtLibFoc_StartUpGetStatus(void *param) {
  int16_t i16Tmp;
  MOTO_INSTANCE *pUserMoto;
  pUserMoto = (MOTO_INSTANCE *)param;

  i16Tmp = pUserMoto->Moto_MsgInfo.flux_Pll_Speed_Filt;
  //	if((pUserMoto->runTime_Monitor.Iab_RmsFilt > 50)&&(i16Tmp < -50))
  //	{
  //		pUserMoto->mMotoRunCfg->bStateDelay = 10;
  //		pUserMoto->mMotoRunCfg->FastStartDelay = 700;
  //		pUserMoto->hsaEstim.runCounter = 0;
  //	}
  //	else
  if ((pUserMoto->runTime_Monitor.Iab_RmsFilt < 25) ||
      ((i16Tmp < 50) && (i16Tmp > -50))) {
    pUserMoto->hsaEstim.iPlusInst_Index++;
    if (pUserMoto->hsaEstim.iPlusInst_Index > 20) {
      if ((i16Tmp > 200) || (i16Tmp < -200))
        pUserMoto->piThetaPll.wIntegralTerm = 0;
      i16Tmp = 0;
    }
  } else if (i16Tmp > -50) {
    //		if(pUserMoto->mMotoRunCfg->FastStartDelay == 0)
    //			pUserMoto->mMotoRunCfg->FastStartDelay = 100;
    if (pUserMoto->hsaEstim.iPlusInst_Index > 0) {
      pUserMoto->hsaEstim.iPlusInst_Index--;
      i16Tmp = 0;
    } else {
      pUserMoto->hsaEstim.iPlusInst_Index = 0;
      pUserMoto->hsaEstim.runCounter = 0;
    }
  }
  return i16Tmp;
}
/*************************************************************************************************/
/**************************************************************************************************
 *Function:		eSpeedCloseLoop_SetReference
 *Description:
 *电机闭环运行状态下，速度设置、返回的值直接赋值给FOC内环输入参数IqRef
 **************************************************************************************************/
/*************************************************************************************************/
//int32_t Iqf_RefSet;
//uint8_t currentRunMode = 0;
//int16_t eSpeedCloseLoop_SetReference(void *pParam) {
//  MOTO_INSTANCE *pMoto;
//  static uint16_t tempdelay = 0;
//  tempdelay++;
//  pMoto = (MOTO_INSTANCE *)pParam;

//  if (pMoto->runTime_Monitor.fault_resetCnt == 0) {
//    if (tempdelay > pMoto->mMotoCfg->SpPw_PiCalc_Interval) {
//      tempdelay = 0;
//      if (pMoto->InterBuff.speedRef_Slow <
//          pMoto->InterBuff.speedRef_Calculate - 1) // 速度控制部分
//      {
//         pMoto->InterBuff.speedRef_Slow ++;
////        pMoto->InterBuff.speedRef_Slow = pMoto->InterBuff.speedRef_Slow + 2;
//      } else if (pMoto->InterBuff.speedRef_Slow >
//                 pMoto->InterBuff.speedRef_Calculate + 1) {
//        // pMoto->InterBuff.speedRef_Slow --;
//        pMoto->InterBuff.speedRef_Slow = pMoto->InterBuff.speedRef_Slow - 2;
//      }

//      if (pMoto->InterBuff.powerRef_Slow <
//          pMoto->InterBuff.powerRef_Calculate - 1) // 功率控制部分
//      {
//        pMoto->InterBuff.powerRef_Slow++;
//      } else if (pMoto->InterBuff.powerRef_Slow >
//                 pMoto->InterBuff.powerRef_Calculate + 1) {
//        pMoto->InterBuff.powerRef_Slow--;
//      }
//    }
//  }
//#ifdef FULLRUN_SWITH_TO_POWERMODE
//  Iqf_RefSet = pMoto->IqdRef.Iq;
//  if (pMoto->InterBuff.speedRef_Slow > pMoto->mMotoCfg->PwrSp_Switch_SpSet) {
//    pMoto->pidSpeed.wIntegralTerm = (Iqf_RefSet << 15);
//    Iqf_RefSet = pMoto->InterBuff.powerRef_Slow;
//    Iqf_RefSet = PI_Controller(&(pMoto->pidPowerLp),
//                               Iqf_RefSet - pMoto->qdPowerFilt.powFilt_out);
//    Iqf_RefSet *= pMoto->mMotoRunCfg->bRun_Dir;
//    currentRunMode = 0xFF;
//  } else
//#endif
//  {
//    Iqf_RefSet *= pMoto->mMotoRunCfg->bRun_Dir;
//    pMoto->pidPowerLp.wIntegralTerm = (Iqf_RefSet << 15);

//    Iqf_RefSet =
//        (pMoto->mMotoRunCfg->bRun_Dir * pMoto->InterBuff.speedRef_Slow);
//    Iqf_RefSet = PI_Controller(
//        &(pMoto->pidSpeed), Iqf_RefSet - pMoto->flux_observer.flux_Pll_Speed);
//    currentRunMode = 0;
//  }
//  return Iqf_RefSet;
//}



/* 修改说明：
   1. 将 Iqf_RefSet 改为局部变量。
   2. 引入 TPINC_PICALC_INTERVAL (加速) 和 TPDEC_PICALC_INTERVAL (减速) 变量。
   3. 采用了代码二的功率模式切换条件 (增加了功率阈值判断)。
   4. 采用了代码二的防高压刹车逻辑 (输出大于0置0)。
*/

// 假设这些变量已经在结构体 mMotoCfg 中定义，或者作为宏定义存在
// #define POWERMODE_POWER_REF  (你的功率参考宏) 
uint8_t currentRunMode = 0;
int16_t eSpeedCloseLoop_SetReference(void *pParam)
{
    MOTO_INSTANCE *pMoto;
    static uint16_t tempdelay = 0;
    int32_t Iqf_RefSet; // 修改点：移入局部变量
    
    tempdelay++;
    pMoto = (MOTO_INSTANCE *)pParam;

    if (pMoto->runTime_Monitor.fault_resetCnt == 0)
    {
        // --- 加减速分离 ---
        if (pMoto->InterBuff.speedRef_Slow < pMoto->InterBuff.speedRef_Calculate - 1) // speedRef_Slow：爬升速度  speedRef_Calculate：目标速度
        {
            // 加速阶段，使用 TPINC
            if (tempdelay > pMoto->mMotoCfg->PiCalcInc_Interval)  // 计时时长是否大于加速步长,大于则 speedRef_Slow 操作
            {
                tempdelay = 0;
                pMoto->InterBuff.speedRef_Slow++;
                // pMoto->InterBuff.speedRef_Slow += 2; // 如需加快加速可取消注释
            }
        }
        else if (pMoto->InterBuff.speedRef_Slow > pMoto->InterBuff.speedRef_Calculate + 1)
        {
            // 减速阶段，使用 TPDEC
            if (tempdelay > pMoto->mMotoCfg->PiCalcDec_Interval) 
            {
                tempdelay = 0;
                pMoto->InterBuff.speedRef_Slow--;
                // pMoto->InterBuff.speedRef_Slow -= 2; // 如需加快减速可取消注释
            }
        }

        // --- 功率斜坡处理  ---
#ifdef FULLRUN_SWITH_TO_POWERMODE
        // 代码二中，功率斜坡没有使用 tempdelay，而是每次循环都调整，跟随更快
        if (pMoto->InterBuff.powerRef_Slow < pMoto->InterBuff.powerRef_Calculate - 1) // 功率是否大于观测功率
        {
            pMoto->InterBuff.powerRef_Slow++;
        }
        else if (pMoto->InterBuff.powerRef_Slow > pMoto->InterBuff.powerRef_Calculate + 1)
        {
            pMoto->InterBuff.powerRef_Slow--;
        }
#endif
    }

#ifdef FULLRUN_SWITH_TO_POWERMODE
    Iqf_RefSet = pMoto->IqdRef.Iq;
    
    // 切换条件更严格，增加了功率判断
//    if ((pMoto->InterBuff.speedRef_Slow > pMoto->mMotoCfg->PwrSp_Switch_SpSet) && 
//        (pMoto->qdPowerFilt.powFilt_out > (POWERMODE_POWER_REF - 500))) 
    if ((pMoto->InterBuff.speedRef_Slow > pMoto->mMotoCfg->PwrSp_Switch_SpSet) &&  // 速度是否大于恒功率切换速度,并且此时恒功率大于设定值
    (pMoto->qdPowerFilt.powFilt_out > 150))
    {
        // 切换到功率模式前的状态清理
        pMoto->runTime_Monitor.bemf_AvrErrTmrCnt = 0; // 代码二新增
        pMoto->pidSpeed.hError = 0;                   // 代码二新增
        
        pMoto->pidSpeed.wIntegralTerm = (Iqf_RefSet << 15);
        Iqf_RefSet = pMoto->InterBuff.powerRef_Slow;
        Iqf_RefSet = PI_Controller(&(pMoto->pidPowerLp),
                                   Iqf_RefSet - pMoto->qdPowerFilt.powFilt_out);
        Iqf_RefSet *= pMoto->mMotoRunCfg->bRun_Dir;
        
        currentRunMode = 0xFF; // 对应代码二的 motoLpMode = 1
    }
    else
#endif
    {
        Iqf_RefSet *= pMoto->mMotoRunCfg->bRun_Dir;
        pMoto->pidPowerLp.wIntegralTerm = (Iqf_RefSet << 15);

        currentRunMode = 0; // 对应代码二的 motoLpMode = 0
        
        Iqf_RefSet = (pMoto->mMotoRunCfg->bRun_Dir * pMoto->InterBuff.speedRef_Slow);
        Iqf_RefSet = PI_Controller(&(pMoto->pidSpeed), 
                                   Iqf_RefSet - pMoto->flux_observer.flux_Pll_Speed);
        
        // 修改点：代码二的防高压/自由落体逻辑
        if(1 == mMainMoto.InterBuff.remCmd)
        {
		    if(Iqf_RefSet > 0)      // 减速刹车Iq会阻止，这样改就不会触发高电压,这样就是自由落体
		    {
		        Iqf_RefSet = 0;
		    }
        }
        else
        {
 		    if(Iqf_RefSet < 0)      // 减速刹车Iq会阻止，这样改就不会触发高电压,这样就是自由落体
		    {
		        Iqf_RefSet = 0;
		    }
        }
    }
    
    return Iqf_RefSet;
}

/*************************************************************************************************/
/*************************************************************************************************/
/**************************************************************************************************
 *Function:		eSpeedToStop_SetReference
 *Description:	电机停机减速控制
 **************************************************************************************************/
/*************************************************************************************************/
CB_Result eSpeedToStop_SetReference(void *pParam) {
  //	MOTO_INSTANCE * pMoto;
  //	int16_t	speed_REF;
  CB_Result result;
  result.value = 0;
  result.result = 0;
  //	pMoto = (MOTO_INSTANCE *)pParam;
  //	if(pMoto->InterBuff.speedRef_Slow > CLOSELOOP_MIN_eRPM_SPEED)
  //	{//停机减速控制
  //		if(pMoto->userRegA < 15)
  //			pMoto->userRegA++;
  //		else
  //		{
  //			pMoto->InterBuff.speedRef_Slow --;
  //			pMoto->userRegA = 0;
  //		}
  ////		pMoto->pidSpeed.hKiGain = SPEEDCNTR_ITERM_STOP;
  ////		pMoto->pidSpeed.hKpGain = SPEEDCNTR_PTERM_STOP;
  //		result.result = 1;
  //		speed_REF = (pMoto->mMotoRunCfg->bRun_Dir *
  //pMoto->InterBuff.speedRef_Slow); 		result.value =
  //PI_Controller(&(pMoto->pidSpeed), speed_REF -
  //pMoto->Moto_MsgInfo.flux_Pll_Speed_Filt);
  //	}
  return result;
}
/**************************************************************************************************/
/*************************************************************************************************/
/*************************************************************************************************/
/*************************************************************************************************/
/**************************************************************************************************
 *Function:		Moto_StartEvent_CallBack
 *Description:	通知应用程序后台正在准备启动运行电机
 **************************************************************************************************/
/*************************************************************************************************/
// int16_t angcomp = CW_LPSTART_EANGLE_COMP;
void Moto_StartEvent_CallBack(void *param) {
  mMainMoto.mPwmOutMode.Pwm_PeriodSet = ADVANCE_TIM_PERIOD - 1;
}
/*************************************************************************************************/
/*************************************************************************************************/
/*************************************************************************************************/
/*************************************************************************************************/
/*************************************************************************************************/
/*************************************************************************************************
 *Function:			BKI_Int_Handle
 *Description:		硬件刹车事件中断处理程序
 *Input:					无
 *Return:				无
 *************************************************************************************************/
void BKI_Int_Handle(void) // COMP0输入，BKI中断
{
  mMainMoto.mPwmOutMode.Pwm_OutMode = PWM_STATE_ALLOFF;
  PtMoto_StopRun(&mMainMoto);
  mMainMoto.runTime_Monitor.MC_Fault_RawFlag |= MC_FAULT_HWIV;
}
/*************************************************************************************************/
/*************************************************************************************************/
/*************************************************************************************************/
void Moto_StopEvent_CallBack(void *param) {
  //	MOTO_INSTANCE * pUserMoto = (MOTO_INSTANCE *)param;
  //	Disable_BKI_Protected();		//关闭刹车及刹车中断
  //	PWM1->MR1 = 1;
  //	PWM1->MR2 = 1;
  //	PWM1->MR3 = 1;
  //	PWM1->TCR |= 0x01;
}
/*************************************************************************************************/
/**************************************************************************************************
*Function:		MotoSlow_CloseLoop_CallBack
*Description:	FOC库速度闭环运行状态下,慢速监控线程周期调用函数。

**************************************************************************************************/
/*************************************************************************************************/
void MotoSlow_CloseLoop_CallBack(void *param) {
  //	MOTO_INSTANCE * pUserMoto = (MOTO_INSTANCE *)param;
}
/*************************************************************************************************/
/*************************************************************************************************/
/**************************************************************************************************
*Function:		MotoSpeed_GetSpeedRef_FromRem
*Description:	根据PC APP下方的参考转速，设置速度PI控制器的输入参数。
                并控制电机启动和停止
**************************************************************************************************/
/*************************************************************************************************/
void MotoSpeed_GetSpeedRef_FromRem(void) {
  uint16_t tmp;
  int16_t iTemp;
  tmp = mMainMoto.InterBuff.speedRef_FromRem;
  if ((tmp > 5) &&
      ((mMainMoto.Moto_MsgInfo.MC_Fault_UserFlag &
        (MC_FAULT_OV | MC_FAULT_UV | MC_FAULT_IV | MC_FAULT_HWIV)) ==
       0)) { //过欠压，软硬件过流异常，不启动电机运行。
    tmp *= mMainMoto.mMotoCfg->noPolesPairs;

    if (tmp > CLOSELOOP_MAX_eRPM_SPEED)
      tmp = CLOSELOOP_MAX_eRPM_SPEED;
    if (tmp < mMainMoto.mMotoCfg->Min_MotoSpeed)
      tmp = mMainMoto.mMotoCfg->Min_MotoSpeed;
    mMainMoto.InterBuff.speedRef_Calculate = tmp;

    if (!PtMoto_IsMotorRunning(&mMainMoto)) {
      mMainMoto.Moto_MsgInfo.MC_Fault_UserFlag =
          0; //每次重启电机，清除故障标志位
      mMainMoto.runTime_Monitor.MC_Fault_RawFlag = 0;
      mMainMoto.runTime_Monitor.MC_Fault_TrpFlag = 0;
      if (mMainMoto.InterBuff.remCmd == 0x00) {
        PtMoto_StartRun(&mMainMoto, DIR_CCW);
      } else {
        PtMoto_StartRun(&mMainMoto, DIR_CW);
      }
      mMainMoto.runTime_Monitor.StartUP_CtrlFlag = 0x80;
      mMainMoto.mMotoRunCfg->FastStartDelay = 0;
    }
  } else if (tmp < 10) {
    mMainMoto.InterBuff.speedRef_Calculate = 0;
    mMainMoto.runTime_Monitor.StartUP_CtrlFlag = 0;
    if (PtMoto_IsMotorRunning(&mMainMoto)) {
      PtMoto_StopRun(&mMainMoto);
      mMainMoto.mMotoCfg->bMoto_ReStartUp_Interval =
          100; // 100 * 2 = 200毫秒启动间隔
    }
  }
}
/*************************************************************************************************/
/*************************************************************************************************/
/*************************************************************************************************/
/*************************************************************************************************/
#ifdef HW_USED_433DECODE
extern uint16_t irCapBuffer[67];
extern uint8_t irCapIndex;
extern uint8_t irCapBufferState;
uint32_t recData = 0;
uint32_t u32temp;
uint8_t u8temp;
uint32_t IrDecode_RawData = 0;

__attribute__((optnone)) uint8_t Scan_RF433_DecBuffer(void) {
  uint8_t index;
  if (irCapBufferState == 0)
    return 0;
  if (irCapBufferState & 0x01) {
    if ((irCapBuffer[0] < 10) && (irCapBuffer[1] > 150)) {
      irCapBufferState = 0;
      return 0;
    } else {
      recData = 0;
      for (index = 0; index < 64; index += 2) {
        recData <<= 1;
        if (irCapBuffer[index] > 50)
          recData |= 0x01;
      }
      irCapBufferState = 0;
      u32temp = (recData >> 4);
      u8temp = (uint8_t)(u32temp & 0x0F);
      for (index = 0; index < 6; index++) {
        u32temp >>= 4;
        u8temp ^= (uint8_t)(u32temp & 0x0F);
      }
      u8temp ^= 0x0A;
      if ((recData & 0x0F) == u8temp) {
        IrDecode_RawData = recData;
        return 1;
      }
    }
  } else if (irCapBufferState & 0x08)
    irCapBufferState = 0;
  return 0;
}

uint8_t LEDPWM_A_DUTYSET = 0;
uint8_t LEDPWM_B_DUTYSET = 0;
void RF433_Command_Process(void) {
  if (IrDecode_RawData == 0)
    return;

  if (IrDecode_RawData == 0xFF00E718) { //开风扇命令
    if (mMainMoto.InterBuff.speedRef_FromRem == 0)
      mMainMoto.InterBuff.speedRef_FromRem = 260;
    else
      mMainMoto.InterBuff.speedRef_FromRem = 0;
  } else if (IrDecode_RawData == 0xFF00EF10) {
    mMainMoto.InterBuff.speedRef_FromRem = 260;
  } else if (IrDecode_RawData == 0xFF00C738) {
    mMainMoto.InterBuff.speedRef_FromRem = 310;
  } else if (IrDecode_RawData == 0xFF00A55A) {
    mMainMoto.InterBuff.speedRef_FromRem = 385;
  } else if (IrDecode_RawData == 0xFF009768) {
    if (LEDPWM_A_DUTYSET > 0)
      LEDPWM_A_DUTYSET--;
  } else if (IrDecode_RawData == 0xFF004FB0) {
    if (LEDPWM_A_DUTYSET < 60)
      LEDPWM_A_DUTYSET++;
  }
  IrDecode_RawData = 0;
}
#endif
/*************************************************************************************************/
/*************************************************************************************************/
/*************************************************************************************************/
/*************************************************************************************************/
#ifdef HW_USED_IRDECODE
extern uint16_t irCapBuffer[67];
extern uint8_t irCapIndex;
extern uint8_t irCapBufferState;
uint32_t IrDecode_RawData = 0;
uint8_t ScanIRDecBuffer(void) {
  uint8_t index;
  uint32_t recData = 0;
  uint32_t u32temp;
  if (irCapBufferState == 0)
    return 0;
  if (irCapBufferState & 0x01) {
    if ((irCapBuffer[0] < 500) && (irCapBuffer[1] > 2000)) {
      irCapBufferState = 0;
      return 0;
    } else {
      recData = 0;
      for (index = 3; index < 67; index += 2) {
        recData <<= 1;
        if (irCapBuffer[index] < 168)
          recData |= 0x01;
      }
      irCapBufferState = 0;
      u32temp = recData ^ 0x00FF00FF;
      u32temp <<= 8;
      u32temp &= 0xFF00FF00;
      if (u32temp == (recData & 0xFF00FF00)) {
        IrDecode_RawData = recData;
        return 1;
      }
    }
  } else if (irCapBufferState & 0x08)
    irCapBufferState = 0;
  return 0;
}

uint8_t LEDPWM_A_DUTYSET = 0;
uint8_t LEDPWM_B_DUTYSET = 0;
void IRCommand_Process(void) {
  if (IrDecode_RawData == 0)
    return;

  if (IrDecode_RawData == 0xFF00E718) { //开风扇命令
    if (mMainMoto.InterBuff.speedRef_FromRem == 0)
      mMainMoto.InterBuff.speedRef_FromRem = 260;
    else
      mMainMoto.InterBuff.speedRef_FromRem = 0;
  } else if (IrDecode_RawData == 0xFF00EF10) {
    mMainMoto.InterBuff.speedRef_FromRem = 260;
  } else if (IrDecode_RawData == 0xFF00C738) {
    mMainMoto.InterBuff.speedRef_FromRem = 310;
  } else if (IrDecode_RawData == 0xFF00A55A) {
    mMainMoto.InterBuff.speedRef_FromRem = 385;
  } else if (IrDecode_RawData == 0xFF009768) {
    if (LEDPWM_A_DUTYSET > 0)
      LEDPWM_A_DUTYSET--;
  } else if (IrDecode_RawData == 0xFF004FB0) {
    if (LEDPWM_A_DUTYSET < 60)
      LEDPWM_A_DUTYSET++;
  }
  IrDecode_RawData = 0;
}

#endif
/*************************************************************************************************/
/*************************************************************************************************/
