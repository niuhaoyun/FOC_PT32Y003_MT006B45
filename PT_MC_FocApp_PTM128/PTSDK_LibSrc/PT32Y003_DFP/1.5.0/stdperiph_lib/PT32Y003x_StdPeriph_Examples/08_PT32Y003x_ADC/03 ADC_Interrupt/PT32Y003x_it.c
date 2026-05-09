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
* @brief CLK_FAIL中断服务函数
* @param None
* @retval None
*/
void PLLFAIL(void)
{
	
}

/**
* @brief IFMC中断服务函数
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
void EXTIB_Handler(void)
{
}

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
void EXTID_Handler(void)
{
	
}



/**
* @brief ADC中断服务函数
* @param None
* @retval None
*/
extern s16 Tx_Index;
extern u8 Conversion_flag;
void ADC_Handler(void)
{
    Tx_Index = ADC_GetConversionValue(ADC);	//获取结果
    Conversion_flag = 1;
    printf("Trigger ADC interrupt !\r\n");
}

/**
* @brief TIMER1中断服务函数
* @param None
* @retval None
*/
void TIM1_Handler(void)
{
	
}

/**
* @brief TIMER2中断服务函数
* @param None
* @retval None
*/
void TIM2_Handler(void)
{
	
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
* @brief HIGH_LVD中断服务函数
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
void UART0_Handler(void)
{
	
}

/**
* @brief UART1中断服务函数
* @param None
* @retval None
*/
void UART1_Handler(void)
{
	
}


/**
  * @}
  */

