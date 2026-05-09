/******************************************************************************
  * @Example LOW_POWER
  * @author  应用开发团队
  * @version V1.5.0
  * @date    2023/9/1
  * @brief   每隔2秒左右进入一次深度睡眠模式,5秒后唤醒
  *          
  ******************************************************************************
  * @attention	串口特性为：波特率9600，1位停止位，奇校验
  * 低功耗测试时
	* 断开仿真器接口（P1）处除VOUT和GND外的所有网络
  * 万用表接入MCU_POWER跳线座(J8),断开外设供电跳线帽（J9）
	* 本例程中，低功耗定时器依赖于内部低速时钟（LSI），该时钟不可关闭
	*
  * 当前的固件仅供指导, 目的是向客户提供有关其产品的编码信息,以节省他们的时间。
  * 对于因此类固件的内容/或客户使用其中包含的编码信息而引起的任何索赔, * Pai-IC 不对任何直接， 间接或继发的损害负责。
  *
  * (C) 版权所有 Pai-IC Microelectronics
  *			
  *****************************************************************************/
	
#include "PT32Y003x.h"

void Software_Delay(void)
{
	u8 i, j,x;
	for(i=0; i<200; i++)
		for(j=0; j<200; j++)
			for(x=0; x<50; x++);
}

/*******************************************************************************
*Function:	UART_GPIO_Config
*Description:	配置UART引脚
*Input:		无
*Return:		无
*Others:
			该函数负责使能UART模块相关引脚
*******************************************************************************/
void UART_GPIO_Config(void)
{
	/* 配置UART管脚的复用功能 */
	GPIO_DigitalRemapConfig(AFIOD, GPIO_Pin_5, AFIO_AF_0,ENABLE);	//PD5 TX0
	GPIO_DigitalRemapConfig(AFIOD, GPIO_Pin_6, AFIO_AF_0,ENABLE);	//PD6 RX0
}

/*******************************************************************************
*Function:	UART_Mode_Config
*Description:	配置UART
*Input:		无
*Return:	无
*Others:
*该函数负责初始化UART模块的工作及其工作方式
*******************************************************************************/
void UART_Mode_Config(void)
{
	UART_InitTypeDef  UART_InitStruct;

	/*初始化UART0*/
	UART_InitStruct.UART_BaudRate = 9600;
	UART_InitStruct.UART_WordLengthAndParity=UART_WordLengthAndParity_8D;
	UART_InitStruct.UART_StopBitLength=UART_StopBitLength_1;
	UART_InitStruct.UART_ParityMode=UART_ParityMode_Odd;
	UART_InitStruct.UART_Receiver=UART_Receiver_Enable;
	UART_InitStruct.UART_LoopbackMode=UART_LoopbackMode_Disable;
	UART_Init(UART0, &UART_InitStruct);

	/*开启UART0的收发功能*/
	UART_Cmd(UART0, ENABLE);
}

/*******************************************************************************
*Function:	UART_Driver
*Description:	UART模块驱动函数
*Input:		无
*Return:		无
*Others:
*******************************************************************************/
void UART_Driver(void)
{
	UART_GPIO_Config();
	UART_Mode_Config();
}

void Timer4_Mode_Config(void)
{
	TIM_TimeBaseInitTypeDef TimeBaseInit;
	NVIC_InitTypeDef NVIC_InitStruct;

	/*使能TIMER4的NVIC控制器*/
	NVIC_InitStruct.NVIC_IRQChannel = TIM4_IRQn;
	NVIC_InitStruct.NVIC_IRQChannelCmd = ENABLE;
	NVIC_InitStruct.NVIC_IRQChannelPriority = 0x03;
	NVIC_Init(&NVIC_InitStruct);
	
	/* 驱动CNT计数器的时钟 = 32khz/(psc+1)*/
	TimeBaseInit.TIM_Prescaler=127;
	TimeBaseInit.TIM_Direction=TIM_Direction_Down;
	TimeBaseInit.TIM_AutoReload=1279;// 5秒
	
	TIM_TimeBaseInit(TIM4, &TimeBaseInit);
	TIM_ITConfig(TIM4, TIM_CR2_ARI, ENABLE);
	TIM_Cmd(TIM4, ENABLE);
}

void Timer4_Disable(void)
{
	TIM_ITConfig(TIM4, TIM_CR2_ARI, DISABLE);
	NVIC_DisableIRQ(TIM4_IRQn);	
	TIM_Cmd(TIM4, DISABLE);
}

void Tim4_Wake_Sleep(void)
{
	GPIO_InitTypeDef GPIO_InitStructure;
	Timer4_Mode_Config();
	printf ("Sleep\r\n");
  Software_Delay();
	UART_Cmd(UART0, DISABLE);
	
	GPIO_AnalogRemapConfig(AFIOA, GPIO_Pin_All, DISABLE);
	GPIO_AnalogRemapConfig(AFIOB, GPIO_Pin_All, DISABLE);
	GPIO_AnalogRemapConfig(AFIOC, GPIO_Pin_All, DISABLE);
	GPIO_AnalogRemapConfig(AFIOD, GPIO_Pin_All, DISABLE);

	GPIO_DigitalRemapConfig(AFIOA, (GPIO_Pin_All),AFIO_AF_None,DISABLE);	//SWD接口不可清除复用
	GPIO_DigitalRemapConfig(AFIOB, GPIO_Pin_All&(~GPIO_Pin_1),AFIO_AF_None,DISABLE);
	GPIO_DigitalRemapConfig(AFIOC, GPIO_Pin_All&(~GPIO_Pin_7),AFIO_AF_None,DISABLE);
	GPIO_DigitalRemapConfig(AFIOD, GPIO_Pin_All&(~GPIO_Pin_1),AFIO_AF_None,DISABLE);

	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_All;			//选择要控制的GPIO引脚
	GPIO_InitStructure.GPIO_Mode=GPIO_Mode_In;
	GPIO_InitStructure.GPIO_Pull=GPIO_Pull_Down;
	GPIO_Init(GPIOA, &GPIO_InitStructure);
	GPIO_Init(GPIOB, &GPIO_InitStructure);
	GPIO_Init(GPIOC, &GPIO_InitStructure);
	GPIO_Init(GPIOD, &GPIO_InitStructure);
	PWR_EnterDeepSleepMode(PWR_DeepSleepEntry_WFE);   //深度睡眠，中断唤醒

	Timer4_Disable();
	UART_Driver();
	printf ("Wake\r\n");
  Software_Delay();
}

int main (void)
{
	UART_Driver();
	while(1)
	{
		Software_Delay();
		Tim4_Wake_Sleep();
	}
}

#ifdef  USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(u8* file, u32 line)
{
	/* User can add his own implementation to report the file name and line number,
	   ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
	printf("Wrong parameters value: file %s on line %d\r\n", file, line);
	/* Infinite loop */
	while (1)
	{
	}
}
#endif


