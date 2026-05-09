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
#include "motoBrd_RamMap.h"
#include "PT_Bldc_AppConfig.h"
#include "PTMC_MotoParam.h"
#include "PTBldc_HwConfig.h"
/*************************************************************************************************/
/*************************************************************************************************/
/*************************************************************************************************/
/*************************************************************************************************/
/*************************************************************************************************/
/*************************************************************************************************/
#ifdef HW_USED_ADCPD6_SPEED
#define		ADCPD6_MIN_VALUE		100.0f
#define		ADCPD6_MAX_VALUE		3900.0f
#define		ADC2SPEED_FFCOEF			((float)(CLOSELOOP_MAX_RPM_SPEED - CLOSELOOP_MIN_RPM_SPEED)/(ADCPD6_MAX_VALUE - ADCPD6_MIN_VALUE))


#define		ADC2SPEED_COEF				(int16_t)(ADC2SPEED_FFCOEF * 8192);
#define		ADC2SPEED_OFFSET			(int16_t)(CLOSELOOP_MAX_RPM_SPEED - ADC2SPEED_FFCOEF * ADCPD6_MAX_VALUE)

 int32_t AdcFlt_Acc = 0;
 int16_t AdcFltOut = 0;

int32_t	MotoSet_RpmSpeed_FromADC_PD5(void)
{
	int32_t temp;
	
	temp = mMainMoto.InterBuff.pInParam.speed_Vref;
	temp = temp - AdcFltOut;
	temp *= 128;
	AdcFlt_Acc += temp;
	AdcFltOut = (int16_t)(AdcFlt_Acc >> 13);
	
	
	temp = AdcFltOut  * ADCVREF_X100;
	mMainMoto.Moto_MsgInfo.Speed_AdcLevel = (temp >> 12);
	
	
	temp = AdcFltOut * ADC2SPEED_COEF;
	temp >>= 13;
	temp += ADC2SPEED_OFFSET;
	if((AdcFltOut > 200)&&(AdcFltOut < 4200))
	{
		if(temp < CLOSELOOP_MIN_RPM_SPEED)
		{
			temp = 0;
		}
		else if(temp > CLOSELOOP_MAX_RPM_SPEED)
			temp = CLOSELOOP_MAX_RPM_SPEED;
	}
	else
	{
		temp = 0;
	}
	return temp;
}
#endif
/*************************************************************************************************/
/*************************************************************************************************/
/*************************************************************************************************/
/*************************************************************************************************/
/*************************************************************************************************/
