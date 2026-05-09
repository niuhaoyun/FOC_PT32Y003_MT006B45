/****************************************************************************************************************************
 * @file     motor_pwm.c
 * @version  V1.00
 * $Revision: 5 $
 * $Date: 15/04/01 5:51p $
 * @brief    
 *
 * @note
 * Copyright (C) 2022 TM. All rights reserved.
******************************************************************************************************************************/
/*****************************************************************************************************************************/
/*****************************************************************************************************************************/
#include "motoTypedef.h"
#include "PTMC_PwmDrv.h"
#include "PT32Y003x.h"
//#include "PTBldc_HwConfig.h"
#include "PT32xx_FocLib.h"
/*************************************************************************************************/
/**************************************************************************************************
*Function:		PWM_OutSet
*Description:	PWM输出控制函数
**************************************************************************************************/
/*************************************************************************************************/
//__attribute__((section("RAMCODE"))) void PWM_OutSet(MOTO_INSTANCE * pUserMoto)
void PWM_OutSet(MOTO_INSTANCE * pUserMoto)
{
	static uint16_t insNextStep = 0;
	switch(pUserMoto->mPwmOutMode.Pwm_OutMode)
	{
		case PWM_STATE_ALLOFF:
			TIM1->TACR = 0x01;
			TIM1->OCR1 = pUserMoto->mMotoCfg->curSample_TripPos;
			PWM_UVW_ALLOff();
			break;
		case PWM_STATE_CHARGE:
			TIM1->TACR = 0x01;
			TIM1->OCR1 = pUserMoto->mMotoCfg->curSample_TripPos;
			Pwm_UVW_HOffLOut(pUserMoto->mPwmOutput.Da,pUserMoto->mPwmOutput.Db,pUserMoto->mPwmOutput.Dc);
			insNextStep = 0x00002000;
			break;
		case PWM_STATE_ALLIGN:
			if((pUserMoto->mMotoRunCfg->InterRunTimeCtrl & 0x1000) == 0)
			{
				TIM1->TACR = 0x01;
				TIM1->OCR1 = (pUserMoto->mMotoCfg->Hfi_InsVol - 600);
				TIM1->OCMR &= 0xFFFF0000;
				if(pUserMoto->Vqd.Vd == 0)
				{
					if(pUserMoto->hsaEstim.runCounter == 3)
						TIM1->OCMR |=insNextStep;
					TIM1->ARR = pUserMoto->mPwmOutMode.Pwm_PeriodSet;
					break;
				}
				if(pUserMoto->hsaEstim.iPlusInst_Index == 0)
				{
					TIM1->OCR2 = pUserMoto->mMotoCfg->Hfi_InsVol;
					TIM1->OCR4 = 0;
					TIM1->OCR3 = 0;
					TIM1->OCMR |= 0x00002020;		//采样IU
					insNextStep = 0x00000020;
				}
				else if(pUserMoto->hsaEstim.iPlusInst_Index == 1)
				{
					TIM1->OCR2 = 0;
					TIM1->OCR4 = pUserMoto->mMotoCfg->Hfi_InsVol;
					TIM1->OCR3 = 0;
					TIM1->OCMR |= 0x00002020;		//采样IV
					insNextStep = 0x00002000;
				}
				else if(pUserMoto->hsaEstim.iPlusInst_Index == 2)
				{
					TIM1->OCR2 = 0;
					TIM1->OCR4 = 0;
					TIM1->OCR3 = pUserMoto->mMotoCfg->Hfi_InsVol;
					TIM1->OCMR |= 0x00002200;		//采样IW
					insNextStep = 0x00000200;
				}
				else if(pUserMoto->hsaEstim.iPlusInst_Index == 3)
				{
					TIM1->OCR2 = 0;
					TIM1->OCR4 = pUserMoto->mMotoCfg->Hfi_InsVol;
					TIM1->OCR3 = 0;
					TIM1->OCMR |= 0x00002200;		//采样IV
					insNextStep = 0x00000200;
				}
				else if(pUserMoto->hsaEstim.iPlusInst_Index == 4)
				{
					TIM1->OCR2 = pUserMoto->mMotoCfg->Hfi_InsVol;
					TIM1->OCR4 = 0;
					TIM1->OCR3 = 0;
					TIM1->OCMR |= 0x00000220;		//采样IU
					insNextStep = 0x00000020;
				}
				else if(pUserMoto->hsaEstim.iPlusInst_Index == 5)
				{
					TIM1->OCR2 = 0;
					TIM1->OCR4 = 0;
					TIM1->OCR3 = pUserMoto->mMotoCfg->Hfi_InsVol;
					TIM1->OCMR |= 0x00000220;		//采样IW
					insNextStep = 0x00002000;
				}
				TIM1->ARR = pUserMoto->mPwmOutMode.Pwm_PeriodSet;
			}
			else
			{
				TIM1->TACR = 0x01;
				TIM1->OCR1 = pUserMoto->mMotoCfg->curSample_TripPos;
				PWMSetUVWDuty(pUserMoto->mPwmOutput.Da,pUserMoto->mPwmOutput.Db,pUserMoto->mPwmOutput.Dc,pUserMoto->mPwmOutMode.Pwm_PeriodSet);
			}
			break;
		case PWM_STATE_FULRUN:
			TIM1->TACR = 0x01;
			TIM1->OCR1 = pUserMoto->mMotoCfg->curSample_TripPos;
			DeadTime_Compensition(pUserMoto);
			PWMSetUVWDuty(pUserMoto->mPwmOutput.Da,pUserMoto->mPwmOutput.Db,pUserMoto->mPwmOutput.Dc,pUserMoto->mPwmOutMode.Pwm_PeriodSet);
			break;
		case PWM_STATE_BREAK:          
			TIM1->TACR = 0x01;
			TIM1->OCR1 = pUserMoto->mMotoCfg->curSample_TripPos;
			Pwm_UVW_HOffLOut(pUserMoto->mPwmOutput.Da,pUserMoto->mPwmOutput.Db,pUserMoto->mPwmOutput.Dc);
			break;
	}
}
/*****************************************************************************************************************************/
/*****************************************************************************************************************************/
/*****************************************************************************************************************************/
/*****************************************************************************************************************************/
/*****************************************************************************************************************************/
/*****************************************************************************************************************************/
