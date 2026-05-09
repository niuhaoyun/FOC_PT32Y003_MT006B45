/******************************************************************************
  * @file    PT32Y003x_it.c
  * @author  应用开发团队
  * @version V1.0.0
  * @date    2022/9/1
  * @brief    This file provides all interrupt service routine.
  *          
  ******************************************************************************
  * @attention
  *
  *
  *****************************************************************************/
  
/* Includes ------------------------------------------------------------------------------------------------*/
#include "PT32Y003x_it.h"
#include "motoBrd_RamMap.h"
#include "PT_Bldc_AppConfig.h"
#include "PTBldc_HwConfig.h"
#include "PT32Y003x_MotoBsp.h"
#include "UserApp_FgOutCtrl.h"
#ifdef UART_USEAS_OSCROPE
#include "uart_Protocal.h"
#endif
/** @defgroup IT
  * @brief IT driver modules
  * @{
  */
  
/* Private typedef -----------------------------------------------------------------------------------------*/
/* Private define ------------------------------------------------------------------------------------------*/
/* Private macro -------------------------------------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------------------------------------*/
/* Private function prototypes -----------------------------------------------------------------------------*/
/* Private functions ---------------------------------------------------------------------------------------*/



/**
* @brief NMI中断服务函数
* @param None
* @retval None
*/
void NMI_Handler(void)
{
}

/**
* @brief HardFault中断服务函数
* @param None
* @retval None
*/
void HardFault_Handler(void)
{
  	while (1);
}

/**
* @brief SVC中断服务函数
* @param None
* @retval None
*/
void SVC_Handler(void)
{
}

/**
* @brief PendSV中断服务函数
* @param None
* @retval None
*/
void PendSV_Handler(void)
{
}

/**
* @brief SysTick中断服务函数
* @param None
* @retval None
*/
void SysTick_Handler(void)
{
}

/**
* @brief PLLFAIL
* @param None
* @retval None
*/
void HSEFAIL(void)
{
}

/**
* @brief IMMC中断服务函数
* @param None
* @retval None
*/
void IMMC_Handler(void)
{
}

/**
* @brief PA中断服务函数
* @param None
* @retval None
*/
void EXTIA_Handler(void)
{
}

/**
* @brief PB中断服务函数
* @param None
* @retval None
*/




#ifdef HW_USED_433DECODE
uint16_t irCapBuffer[67];
uint8_t	 irCapIndex;
uint8_t  irCapBufferState = 0;
//__attribute__((section("RAMCODE"))) void EXTIB_Handler(void)
void EXTIB_Handler(void)
{
	uint16_t temp;
	temp = TIM3->CNT;
	if(TIM3->SR & 0x01)
	{
		TIM3->CR1 |= 0x02;			//重新初始化计数器
		TIM3->SR |= 0x01;
		irCapIndex = 0;
		irCapBufferState = 0;
	}
	else if(temp > 15)
	{
		if(temp > 300)
		{
			TIM3->CR1 |= 0x02;		//重新初始化计数器
			if(irCapIndex >= 64)
				irCapBufferState |= 0x01;		//完整数据帧
			irCapIndex = 0;
		}
		else if(irCapBufferState == 0)
		{
			if(irCapIndex > 65)			irCapIndex = 0;
			irCapBuffer[irCapIndex] = temp;
			if((GPIOB->DR & 0x10) != 0)		TIM3->CR1 |= 0x02;					//重新初始化计数器
			if(irCapIndex == 65)
				irCapBufferState |= 0x01;		//完整数据帧
			irCapIndex++;
		}
	}
	EXTIB->IF |= EXTI_IT_4;
}
#endif


/**
* @brief PC中断服务函数
* @param None
* @retval None
*/
void EXTIC_Handler(void)
{
}

/**
* @brief PD中断服务函数
* @param None
* @retval None
*/

void EXTIB_Handler(void)
{

}

#ifdef HW_USED_PWMSPEED
uint8_t cap_Flag = 0;
uint16_t speed_cnt = 0;

void EXTID_Handler(void)
{

	speed_cnt = TIM3->CNT;
	TIM3->CR1 |= 0x02;//重新初始化计数器
	
	if(EXTID->IF & EXTI_IT_6)
	{
		EXTID->IF |= EXTI_IT_6;
		if(GPIOD->DR & 0x40)
		{
			Rising_T = speed_cnt;//第一个上升沿TIM3的计数值
			cap_Flag |= 1;
		}
		else
		{
			Falling_T = speed_cnt;//第一个下降沿TIM3的计数值
			cap_Flag |= 2;
		}
	}
}
#else
void EXTID_Handler(void)
{
}
#endif


#ifdef HW_USED_IRDECODE
uint16_t irCapBuffer[67];
uint8_t	 irCapIndex;
uint8_t  irCapBufferState = 0;
//__attribute__((section("RAMCODE"))) void EXTID_Handler(void)
void EXTID_Handler(void)
{
	uint16_t temp;
	temp = TIM3->CNT;
	if(TIM3->SR & 0x01)
	{
		TIM3->CR1 |= 0x02;			//重新初始化计数器
		TIM3->SR |= 0x01;
		irCapIndex = 0;
		irCapBufferState = 0;
	}
	else if(temp > 15)
	{
		if(temp > 2000)
		{
			TIM3->CR1 |= 0x02;		//重新初始化计数器
			irCapBufferState |= 0x08;
		}
		else if(irCapBufferState == 0)
		{
			if(irCapIndex > 66) irCapIndex = 0;
			irCapBuffer[irCapIndex] = temp;
			if((GPIOD->DR & 0x40) == 0)		TIM3->CR1 |= 0x02;					//重新初始化计数器
			if(irCapIndex == 66)					irCapBufferState |= 0x01;		//完整数据帧
			irCapIndex++;
		}
	}
	EXTID->IF |= EXTI_IT_6;
}
#endif

/**
* @brief ADC中断服务函数
* @param None
* @retval None
*/
void ADC_Handler(void)
{
		mMainMoto.InterBuff.runPwmCounter++;
		if(mMainMoto.InterBuff.runPwmCounter < mMainMoto.InterBuff.runPwmScale)
		{
			ReadAdcCur_RawData(&mMainMoto);					//ADC采样输入 --  6微秒采样时间
			return;
		}
//		GPIOB->MASKL[0x01] = 0x01;							//用于示波器查看FOC计算时间
		ReadAdcCur_RawData(&mMainMoto);					//ADC采样输入 --  6微秒采样时间
		mMainMoto.InterBuff.runPwmCounter = 1;
		PtLib_MotoContrllLoop(&mMainMoto);
//		GPIOB->MASKL[0x01] = 0x00;							//用于示波器查看FOC计算时间
#ifdef UART_USEAS_OSCROPE
#ifdef UART_USEFOR_DEBUG
#else
		if(FocLibScrope_UpdTxData(mMainMoto.motoState_now,(uint8_t)mMainMoto.runTime_Monitor.MC_Fault_RawFlag))
			SetUart_FullEmpInterrupt_Enable();
#endif
#endif
}

/**
* @brief TIMER1中断服务函数
* @param None
* @retval None
*/
#ifdef HW_USED_IRDECODE
uint8_t LEDPwm_TCounter =0;
extern uint8_t		LEDPWM_A_DUTYSET;
extern uint8_t		LEDPWM_B_DUTYSET;
#endif

void TIM1_Handler(void)
{
	if(TIM1->SR & PWM_IT_ARI)
	{
		TIM1->SR |= PWM_IT_ARI;					//clear interrupt flag
#ifdef HW_USED_IRDECODE
		if(LEDPwm_TCounter > 59)		LEDPwm_TCounter = 0;
		if(LEDPwm_TCounter < LEDPWM_A_DUTYSET)
			GPIOD->MASKL[0x20] = 0x20;
		else
			GPIOD->MASKL[0x20] = 0x00;
		if(LEDPwm_TCounter < LEDPWM_B_DUTYSET)
			GPIOC->MASKL[0x80] = 0x80;
		else
			GPIOC->MASKL[0x80] = 0x00;
		LEDPwm_TCounter++;
#endif
		
#ifdef FG_OUTPUT_ENABLE
		if(mFg_OutPut_Ctrl.FG_Output_Period < 9999)
		{
			mFg_OutPut_Ctrl.FG_Output_Counter++;
			if(mFg_OutPut_Ctrl.FG_Output_Counter >= mFg_OutPut_Ctrl.FG_Output_Period)
			{
				mFg_OutPut_Ctrl.FG_Output_Counter = 0;
				mFg_OutPut_Ctrl.fg_outLevelCnt+=0x20;  // 修改：从0x40改为0x20
				GPIOD->MASKL[0x20] = mFg_OutPut_Ctrl.fg_outLevelCnt;  // 修改：从0x40改为0x20
			}
		}
		else
		{
			mFg_OutPut_Ctrl.FG_Output_Counter = 0;
			mFg_OutPut_Ctrl.fg_outLevelCnt = 0;
			GPIOD->MASKL[0x20] = 0;  // 修改：从0x40改为0x20
		}
#endif
	}
//	else if((TIM1->BDTR & PWM_BDTR_BKE)&&(TIM1->SR & PWM_FLAG_BIF))
//	{
//																			//PWM已经停止输出，逆变器已经处于默认的初始开关状态
//		TIM1->SR |= PWM_FLAG_BIF;					//清除刹车标志位
//		mMainMoto.runTime_Monitor.RtFualt_DectState |= 0x100;
//	}
}

/**
* @brief TIMER2中断服务函数
* @param None
* @retval None
*/
void TIM2_Handler(void)
{
	TIM2->SR = TIM_FLAG_ARF;
	timeTick_Base2ms++;
	timeTick2ms_Flag = 0xFF;
}

/**
* @brief TIMER3中断服务函数
* @param None
* @retval None
*/
void TIM3_Handler(void)
{
}

/**
* @brief TIMER4中断服务函数
* @param None
* @retval None
*/
void TIM4_Handler(void)
{
}

/**
* @brief PVD中断服务函数
* @param None
* @retval None
*/
void PVD_Handler(void)
{
}

/**
* @brief I2C0中断服务函数
* @param None
* @retval None
*/
void I2C0_Handler(void)
{
}


/**
* @brief SPI0中断服务函数
* @param None
* @retval None
*/
void SPI0_Handler(void)
{
}


/**
* @brief UART0中断服务函数
* @param None
* @retval None
*/
#ifdef UART_USEFOR_DEBUG
extern UART_TX_PACKET		mUartRxPacket;
extern uint8_t					mUartRxIndex;
extern uint8_t					rxIdelCount;
#endif
void UART0_Handler(void)
{
#ifdef UART_DBGPORT_UART0
	uint8_t temp;
	if(UART0->SR & 0xE0)
		UART0->SR = 0x70;
//	if((UART0->IE & UART_IT_TXEI)&&(UART0->SR & UART_SR_TXE))
//	{
//#ifdef UART_USEAS_OSCROPE
////			if(PtUartPro_Tx_OscopeData((uint32_t *)&(UART0->DR),4))
////			{
//					UART0->IE  = 0;			//stop fifo tx empty interrupt
////			}
//#endif
//	}
	if(UART0->SR & UART_SR_RXF)
	{
#ifdef UART_USEFOR_DEBUG
		if((mUartRxIndex & 0x0B) == 0)
		{
			if(rxIdelCount > 10)	mUartRxIndex = 0;
			mUartRxPacket.txBuffer[mUartRxIndex++] = UART0->DR;
			mUartRxPacket.txBuffer[mUartRxIndex++] = UART0->DR;
			mUartRxPacket.txBuffer[mUartRxIndex++] = UART0->DR;
			mUartRxPacket.txBuffer[mUartRxIndex++] = UART0->DR;
			rxIdelCount = 0;
		}
		else if((mUartRxIndex & 0x08) != 0)
		{
			temp = UART0->DR;
			temp = UART0->DR;
			temp = UART0->DR;
			temp = UART0->DR;
		}
#endif
	}
#endif
}

/**
* @brief UART1中断服务函数
* @param None
* @retval None
*/
void UART1_Handler(void)
{
#ifdef UART_DBG_SWD_UART1
	uint8_t temp;
	if(UART1->SR & 0xE0)
		UART1->SR = 0x70;
	if(UART1->SR & UART_SR_RXF)
	{
#ifdef UART_USEFOR_DEBUG
		if((mUartRxIndex & 0x0B) == 0)
		{
			if(rxIdelCount > 10)	mUartRxIndex = 0;
			mUartRxPacket.txBuffer[mUartRxIndex++] = UART1->DR;
			mUartRxPacket.txBuffer[mUartRxIndex++] = UART1->DR;
			mUartRxPacket.txBuffer[mUartRxIndex++] = UART1->DR;
			mUartRxPacket.txBuffer[mUartRxIndex++] = UART1->DR;
			rxIdelCount = 0;
		}
		else if((mUartRxIndex & 0x08) != 0)
		{
			temp = UART1->DR;
			temp = UART1->DR;
			temp = UART1->DR;
			temp = UART1->DR;
		}
#endif
	}
#endif
}


/**
  * @}
  */

