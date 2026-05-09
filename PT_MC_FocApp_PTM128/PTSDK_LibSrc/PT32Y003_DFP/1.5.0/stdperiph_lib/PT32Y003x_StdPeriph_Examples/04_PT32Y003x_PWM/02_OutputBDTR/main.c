  /******************************************************************************
  * @Example OutputBrake
  * @author  应用开发团队
  * @version V1.5.0
  * @date    2023/9/1
  * @brief   使用PWM，输出固定占空比方波，配置死区时间，进行刹车动作
	* 1、通过示波器，测量
	* 	PC6,TIM1 CH1
	* 	PD4,TIM1 CH1N
	* 	可以观察得知，CH1的输出占空比为80，CH1N输出占空比为48
  * 	这是因为PWM配置为重装载值99+1=100，比较值为64，在设置为向上计数、PWM1输出模式时
  *		占空比应为64%，但由于配置了16个计数的死区时间，将使得原本的占空比变为64+16=80，64-16=48
	* 2、同时，本例程也配置了外部管脚输入刹车：
	* 	将PB5短接至VDD时，原本的输出会停止，断开后恢复输出
	*   将PB5短接至GND时，PWM正常输出
	*   注意，当PB5浮空时，由于电平浮动，会导致PWM输出停止
	* 3、同时，本例程也同步配置了软件输入刹车：
	*   按下User Key时，PWM输出会停止
	*   松开User Key时，PWM恢复输出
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

/**
* @brief 配置TIM1的复用引脚
* @param 无
* @retval 无
*/
void TIM_GPIO_Config(void)
{
	GPIO_DigitalRemapConfig(AFIOC, GPIO_Pin_6, AFIO_AF_2,ENABLE);//TIM1 CH1
  GPIO_DigitalRemapConfig(AFIOD, GPIO_Pin_4, AFIO_AF_1,ENABLE);//TIM1 CH1N
	GPIO_DigitalRemapConfig(AFIOB, GPIO_Pin_5, AFIO_AF_1,ENABLE);//Brake Pin
}

void User_Key_Config(void)
{
	GPIO_InitTypeDef GPIO_InitStruct;
	GPIO_InitStruct.GPIO_Mode=GPIO_Mode_In;
	GPIO_InitStruct.GPIO_Pin=GPIO_Pin_3;
	GPIO_InitStruct.GPIO_Pull=GPIO_Pull_Up;
	GPIO_Init(GPIOC,&GPIO_InitStruct);
	GPIO_DigitalRemapConfig(AFIOC, GPIO_Pin_3, AFIO_AF_None,DISABLE);
	GPIO_SetBits(GPIOC,GPIO_Pin_3);
}
/**
* @brief 配置TIM1工作方式
* @param 无
* @retval 无
*/
void TIM_Mode_Config(void)
{
	PWM_TimeBaseInitTypeDef PWM_TimeBaseInitType;
	PWM_OCInitTypeDef OutInit;
	PWM_BDTRInitTypeDef BDTR_Init;
	/* 中央计数模式 -- 不开启 */
	PWM_TimeBaseInitType.PWM_CenterAlignedMode = PWM_CenterAlignedMode_Disable;
	/* 计数器计数模式，设置为向上计数 */
	PWM_TimeBaseInitType.PWM_Direction = PWM_Direction_Up;
	/* 周期匹配寄存器,累计MR0+1个频率后产生一个更新或者中断 */
	PWM_TimeBaseInitType.PWM_AutoReloadValue = 99;
	/* 驱动CNT计数器的时钟 = Fcksys/(psc+1)*/
	PWM_TimeBaseInitType.PWM_Prescaler = 63;
	/* 初始化TIM1*/
	PWM_TimeBaseInit(TIM1,&PWM_TimeBaseInitType);
	/* 配置为PWM输出通道为1通道*/
	OutInit.PWM_Channel =PWM_Channel_1;
	/* 配置为PWM输出模式 */	
	OutInit.PWM_OCMode = TIM_OCMode_PWM1;
	/* 配置输出和互补输出 */
	OutInit.PWM_OCNOutput = PWM_OCNOutput_Enable;		
	OutInit.PWM_OCOutput = PWM_OCOutput_Enable;  
	/* 设置PWM空闲时候的输出电平状态 */	
	OutInit.PWM_OCIdleState = PWM_OCIdleState_Low;
	OutInit.PWM_OCNIdleState = PWM_OCNIdleState_Low;
	/* 配置PWM输出的占空比 P = (PWM_OCValue+1) / (PWM_AutoReloadValue+1)*/	
	OutInit.PWM_OCValue = 0;
    /* 配置PWM比较输出极性*/	
	OutInit.PWM_OCPolarity = PWM_OCPolarity_High;
  OutInit.PWM_OCNPolarity = PWM_OCNPolarity_High;
	/* 初始化PWM输出 */
	PWM_OCInit(TIM1, &OutInit);
	
	BDTR_Init.PWM_Break=PWM_Break_Enable;//使能刹车
	BDTR_Init.PWM_BreakSource=PWM_BreakSource_BKIN|PWM_BreakSource_SW;//刹车输入源选择为外部管脚和软件输入
	BDTR_Init.PWM_BreakPolarity=PWM_BreakPolarity_High;//刹车输入源高电平有效
	BDTR_Init.PWM_BreakSoftwareControl=PWM_BreakSoftwareControl_Disable;
	BDTR_Init.PWM_BreakInput=PWM_BreakInput_TIMIdle;//刹车时不强制关闭PWM
	BDTR_Init.PWM_DeadTime=64*16;//配置死区时间，为16个计数
  PWM_BDTRInit(TIM1,&BDTR_Init);
	/* 使能PWM */
	PWM_Cmd(TIM1,ENABLE);
}

/**
* @brief 延时函数
* @param 无
* @retval 无
*/
void Delay(u32 delay)
{
	while(delay > 0)
		delay--;
}

u8 User_key_flag=1;
int main()
{
	/*TIM1配置*/
	TIM_GPIO_Config();
	TIM_Mode_Config();
	User_Key_Config();
	PWM_SetOCxValue(TIM1, PWM_Channel_1, 64);
	while(1)
	{
		Delay(1000);
	  if(GPIO_ReadDataBit(GPIOC,GPIO_Pin_3)&&(User_key_flag==0))
		{
			PWM_SoftwareBreak_CMD(TIM1,DISABLE);
			User_key_flag=1;
		}
		if((!GPIO_ReadDataBit(GPIOC,GPIO_Pin_3))&&(User_key_flag==1))
		{
			PWM_SoftwareBreak_CMD(TIM1,ENABLE);
			User_key_flag=0;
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
