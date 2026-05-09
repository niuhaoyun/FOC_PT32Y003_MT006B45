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
/*************************************************************************************************/
/*************************************************************************************************/
/*************************************************************************************************/
#ifdef HW_USED_PWMSPEED
/*************************************************************************************************/
/*************************************************************************************************/
// TIM3配置用于捕获PWM输入高低电平时间 -- PWM输入占空比调速 -- PWM输入频率：1Khz
/*************************************************************************************************/
void TIMER3_Mode_Config(void)
{
	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStruct; // 定义一个NVIC_InitTypeDef类型的结构体

	TIM_TimeBaseInitStruct.TIM_Prescaler = 47;				 // 1us
	TIM_TimeBaseInitStruct.TIM_AutoReload = 5000;			 // 5ms
	TIM_TimeBaseInitStruct.TIM_Direction = TIM_Direction_Up; // 向上计数
	TIM_TimeBaseInit(TIM3, &TIM_TimeBaseInitStruct);		 // 初始化TIM3

	TIM_Cmd(TIM3, ENABLE); // 开启TIM3
}
/*************************************************************************************************/
/*************************************************************************************************/
// PD5 IO输入，电平变化中断
/*************************************************************************************************/
void SpeedCap_GPIO_Config(void)
{
	NVIC_InitTypeDef NVIC_InitStruct;
	GPIO_InitTypeDef GPIO_InitStructure;

	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_In;
	GPIO_InitStructure.GPIO_Pull = GPIO_Pull_Down;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_6; // SPEED PIN
	GPIO_Init(GPIOD, &GPIO_InitStructure);

	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_6; // PC7
	GPIO_Init(GPIOC, &GPIO_InitStructure);
	GPIO_DigitalRemapConfig(AFIOC, GPIO_Pin_7, AFIO_AF_1, ENABLE); // SWDIO(PC7)设置为IO输入模式

	EXTI_ITConfig(EXTID, EXTI_IT_6, ENABLE);
	EXTI_TriggerTypeConfig(EXTID, EXTI_Pin_6, EXTI_Trigger_RisingFalling);
	GPIOD->CSS |= 0x40;
	NVIC_InitStruct.NVIC_IRQChannel = EXTID_IRQn;
	NVIC_InitStruct.NVIC_IRQChannelPriority = 0x00;
	NVIC_InitStruct.NVIC_IRQChannelCmd = ENABLE;
	NVIC_Init(&NVIC_InitStruct);
	EXTI_ClearFlag(EXTID, EXTI_FLAG_6);
}
/*************************************************************************************************/
/*************************************************************************************************/
/*************************************************************************************************/
/*************************************************************************************************/
/*************************************************************************************************/
/*************************************************************************************************/
/*************************************************************************************************/
/*************************************************************************************************/
/*************************************************************************************************/
uint16_t Rising_T = 0;
uint16_t Falling_T = 0;

int32_t PwmSpFlt_Acc = 0;
int16_t PwmSpFltOut = 0;
uint8_t PwmCloseCnt = 0;

int32_t MotoSet_RpmSpeed_FromPwm_PD6(void)
{
	uint16_t CAP_T = 0;
	uint16_t R_T = 0;
	static uint32_t temp = 0;
	static uint8_t scanDelay = 10;

	if (scanDelay > 0)
	{
		scanDelay--;
	}
	else
	{
		scanDelay = 10;
		if (cap_Flag == 1)
		{
			R_T = Falling_T;
			CAP_T = 10 + R_T;
		}
		else if (cap_Flag == 2)
		{
			R_T = 10;
			CAP_T = Rising_T + R_T;
		}
		else if (cap_Flag == 3)
		{
			R_T = Falling_T;
			CAP_T = Rising_T + Falling_T;
			PwmCloseCnt = 0;
		}

		cap_Flag = 0;

		if (TIM3->SR & 0x01)
		{
			TIM3->SR |= 0x01;
			if (GPIOD->DR & 0x40)
			{
				temp = PWMSPEED_MAP_MAX;
				PwmSpFlt_Acc = PWMSPEED_MAP_MAX;
				PwmSpFlt_Acc <<= 15;
				PwmCloseCnt = 0;
			}
			else
			{
				PwmCloseCnt++;
				if (PwmCloseCnt > 2)
				{
					PwmCloseCnt = 0;
					temp = 0;
					PwmSpFlt_Acc = 0;
					PwmSpFltOut = 0;
				}
			}
		}
		else if (R_T < 15)
		{
			temp = 0;
			PwmSpFlt_Acc = 0;
			PwmSpFltOut = 0;
		}
		else
		{
			temp = R_T * (PWMSPEED_MAP_MAX - PWMSPEED_MAP_MIN);
			temp = temp / CAP_T;
			temp += PWMSPEED_MAP_MIN;

			temp = temp - PwmSpFltOut;
			temp *= 512;
			PwmSpFlt_Acc += temp;
			PwmSpFltOut = (int16_t)(PwmSpFlt_Acc >> 15);
			temp = PwmSpFltOut;
			if (temp < PWMSPEED_MAP_MIN)
				temp = PWMSPEED_MAP_MIN;
		}
	}
	return temp;
}
#endif
/*************************************************************************************************/
/*************************************************************************************************/
