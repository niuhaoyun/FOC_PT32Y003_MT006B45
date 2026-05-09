  /******************************************************************************
  * @Example PWM
  * @author  应用开发团队
  * @version V1.5.0
  * @date    2023/9/1
  * @brief   使用PWM，通过调整占空比，实现呼吸灯效果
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

/**
* @brief 配置TIM1的复用引脚
* @param 无
* @retval 无
*/
void TIM_GPIO_Config(void)
{
	GPIO_DigitalRemapConfig(AFIOC, GPIO_Pin_6, AFIO_AF_2,ENABLE);//CH1
  GPIO_DigitalRemapConfig(AFIOD, GPIO_Pin_4, AFIO_AF_1,ENABLE);//CH1N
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
	/* 时钟选择 */
	PWM_TimeBaseInitType.PWM_ClockSource = PWM_ClockSource_SYSCLK;
	/* 中央计数模式 -- 不开启 */
	PWM_TimeBaseInitType.PWM_CenterAlignedMode = PWM_CenterAlignedMode_Disable;
	/* 计数器计数模式，设置为向上计数 */
	PWM_TimeBaseInitType.PWM_Direction = PWM_Direction_Up;
	/* 周期匹配寄存器,累计MR0+1个频率后产生一个更新或者中断 */
	PWM_TimeBaseInitType.PWM_AutoReloadValue = 10000;
	/* 驱动CNT计数器的时钟 = Fcksys/(psc+1)*/
	PWM_TimeBaseInitType.PWM_Prescaler = 47;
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
	/* 使能PWM */
	PWM_Cmd(TIM1,ENABLE);
}

/**
* @brief 延时函数
* @param 无
* @retval 无
*/
void Delay(uint32_t delay)
{
	while(delay > 0)
		delay--;
}

/**
* @brief 设置PWM占空比函数
* @param duty:定时器重装载值
* @retval 无
*/
void Set_Pwm_Duty(u16 duty)
{
	if(duty >= TIM1->ARR)
		duty = (TIM1->ARR -1);
	TIM1->OCR1 = duty;
}
u32 cnt_mode = 1;
int main()
{
	u16 duty = 0;

	/*TIM1配置*/
	TIM_GPIO_Config();
	TIM_Mode_Config();

	while(1)
	{
		Delay(500);        
		if(duty == 10000) cnt_mode = 0;       
		else if(duty == 0) cnt_mode = 1;
		if(cnt_mode == 1) duty++;
		else  duty--;
		Set_Pwm_Duty(duty);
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
