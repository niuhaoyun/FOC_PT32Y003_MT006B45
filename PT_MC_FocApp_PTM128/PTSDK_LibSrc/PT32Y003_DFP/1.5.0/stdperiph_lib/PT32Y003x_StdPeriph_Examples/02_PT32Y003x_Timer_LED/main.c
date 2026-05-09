/******************************************************************************
  * @Example Timer_LED
  * @author  应用开发团队
  * @version V1.5.0
  * @date    2023/9/1
  * @brief   通过定时器，每1s闪烁PC6上的led灯
  *          
  ******************************************************************************
  * @attention	 
  *  使用该例程：
  *  需要将外设供电跳线接上
  *
  * 当前的固件仅供指导, 目的是向客户提供有关其产品的编码信息,以节省他们的时间。
  * 对于因此类固件的内容/或客户使用其中包含的编码信息而引起的任何索赔, * Pai-IC 不对任何直接， 间接或继发的损害负责。
  *
  * (C) 版权所有 Pai-IC Microelectronics
  *****************************************************************************/
	
#include "PT32Y003x.h" 

#define		LED_PROT_RED		GPIOD
#define		LED_PIN_RED	    GPIO_Pin_3

#define		LED_RED_OFF()	GPIO_SetBits(LED_PROT_RED, LED_PIN_RED)
#define		LED_RED_ON()	GPIO_ResetBits(LED_PROT_RED, LED_PIN_RED)

void Software_Delay(void)//延时函数
{
	u8 i, j,x;
	for(i=0; i<200; i++)
		for(j=0; j<200; j++)
			for(x=0; x<20; x++);
}

void LED_Driver(void)
{
	GPIO_InitTypeDef GPIO_InitStructure;				//定义一个GPIO_InitTypeDef类型的结构体
	GPIO_InitStructure.GPIO_Pin = LED_PIN_RED;			//选择要控制的GPIO引脚
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OutPP;		//设置引脚模式为通用推挽输出
	GPIO_InitStructure.GPIO_Pull = GPIO_Pull_NoPull;	//无偏置
	GPIO_Init(LED_PROT_RED, &GPIO_InitStructure);				//调用库函数，初始化GPIO
		
  GPIO_SetBits(LED_PROT_RED, LED_PIN_RED);					//设置GPIO状态
}

/**
* @brief 配置TIM2工作方式
* @param 无
* @retval 无
*/
void TIM2_Int_Diver(void)
{
	NVIC_InitTypeDef NVIC_InitStruct;								//定义一个NVIC_InitTypeDef类型的结构体
	TIM_TimeBaseInitTypeDef  TIM_TimeBaseInitStruct;//定义一个NVIC_InitTypeDef类型的结构体
	
	TIM_TimeBaseInitStruct.TIM_Prescaler = 4800-1;										 //48M/4800=0.01MHZ
	TIM_TimeBaseInitStruct.TIM_AutoReload = 10000;									 //0.01MHZ*10000=1HZ
	TIM_TimeBaseInitStruct.TIM_Direction = TIM_Direction_Up;					 //向上计数
	TIM_TimeBaseInit(TIM2, &TIM_TimeBaseInitStruct);									 //初始化TIM2
	
	TIM_ITConfig(TIM2,TIM_IT_ARI,ENABLE);									//定时中断初始化
	
	NVIC_InitStruct.NVIC_IRQChannel=TIM2_IRQn;								//定时中断源设置
	NVIC_InitStruct.NVIC_IRQChannelPriority=0x00;							//中断优先级设置
	NVIC_InitStruct.NVIC_IRQChannelCmd=ENABLE;								//使能NVIC控制器
	NVIC_Init(&NVIC_InitStruct);															//初始化NVIC	
	
	TIM_Cmd(TIM2, ENABLE);																		//开启TIM2
}

u8 TIM_IT_FLAG=0;
int main (void)
{
	LED_Driver();
    TIM2_Int_Diver();
    while(1)
    {
      if(TIM_IT_FLAG)	//获取标志是否被设置
			{
				LED_RED_OFF();
			}
		  else
			{
				LED_RED_ON();
			} 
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
	printf("Wrong parameters value: file %s on line %ld\r\n", file, line);
	/* Infinite loop */
	while (1)
	{
	}
}
#endif
