/**
 ****************************************************************************************************************************
 * @file    Project/PT32x031_StdPeriph_Templates/main.c
 * @author  应用开发团队
 * @version V1.0.0
 * @date    2020/04/28
 * @brief   Main 主函数
 ****************************************************************************************************************************
 * @attention
 *
 *
 ****************************************************************************************************************************
 */
#include "PTBldc_HwConfig.h"
#include "PT32xx_FocLib.h"
#include "PT_Bldc_AppConfig.h"
#include "main.h"

#ifdef UART_USEAS_OSCROPE
#include "uart_Protocal.h"
#endif
/*****************************************************************************************************************************/
/*****************************************************************************************************************************/
/*****************************************************************************************************************************/
/*****************************************************************************************************************************/
/*****************************************************************************************************************************/
/*****************************************************************************************************************************/
/*****************************************************************************************************************************/
/*****************************************************************************************************************************/
void GPIO_Config(void)
{
  GPIO_InitTypeDef GPIO_InitStructure;
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OutPP;
  GPIO_InitStructure.GPIO_Pull = GPIO_Pull_NoPull;

  GPIO_InitStructure.GPIO_Pin = GPIO_Pin_3 | GPIO_Pin_4 | GPIO_Pin_5;
  GPIO_Init(GPIOC, &GPIO_InitStructure);
  GPIOA->MASKL[0x38] = 0;
}
/****************************************************************************************************************************
 * @brief  UART GPIO 配置,工作参数配置
 * @param  无
 * @retval 无
 ****************************************************************************************************************************/

#ifdef UART_USEAS_OSCROPE
void UART_Config(void)
{
  UART_InitTypeDef UART_InitStruct;
  NVIC_InitTypeDef NVIC_InitStruct;
#ifdef UART_USEFOR_DEBUG
  /* 配置UART管脚的复用功能 */
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
#ifdef UART_DBGPORT_UART0
  ////在线调试使用 PD5/PD6
  GPIO_DigitalRemapConfig(AFIOD, GPIO_Pin_5, AFIO_AF_0, ENABLE); // PD5 TX0
  GPIO_DigitalRemapConfig(AFIOD, GPIO_Pin_6, AFIO_AF_0, ENABLE); // PD6 RX0
  //++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
  //++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
  /*初始化UART0*/
  UART_InitStruct.UART_BaudRate = 115200;
  UART_InitStruct.UART_WordLengthAndParity = UART_WordLengthAndParity_8D;
  UART_InitStruct.UART_StopBitLength = UART_StopBitLength_1;
  UART_InitStruct.UART_ParityMode = UART_ParityMode_Even;
  UART_InitStruct.UART_Receiver = UART_Receiver_Enable;
  UART_InitStruct.UART_LoopbackMode = UART_LoopbackMode_Disable;
  UART_Init(UART0, &UART_InitStruct);

  UART_ITConfig(UART0, UART_IT_RXFI, ENABLE);
  /*开启UART0的收发功能*/
  UART_Cmd(UART0, ENABLE);

  //	串口默认只使能接收中断
  NVIC_InitStruct.NVIC_IRQChannel = UART0_IRQn;
  NVIC_InitStruct.NVIC_IRQChannelCmd = ENABLE;
  NVIC_InitStruct.NVIC_IRQChannelPriority = 0;
  NVIC_Init(&NVIC_InitStruct);
#endif

#ifdef UART_DBG_SWD_UART1
  // 在线调试使用 SWD 的引脚复用 --  注意SWD切换为串口,SWD将无法在线调试
  GPIO_DigitalRemapConfig(AFIOD, GPIO_Pin_1, AFIO_AF_1, ENABLE); // PD1 RX1
  GPIO_DigitalRemapConfig(AFIOC, GPIO_Pin_7, AFIO_AF_3, ENABLE); // PC7 TX1
  //++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
  //++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
  /*初始化UART1*/
  UART_InitStruct.UART_BaudRate = 115200;
  UART_InitStruct.UART_WordLengthAndParity = UART_WordLengthAndParity_8D;
  UART_InitStruct.UART_StopBitLength = UART_StopBitLength_1;
  UART_InitStruct.UART_ParityMode = UART_ParityMode_Even;
  UART_InitStruct.UART_Receiver = UART_Receiver_Enable;
  UART_InitStruct.UART_LoopbackMode = UART_LoopbackMode_Disable;
  UART_Init(UART1, &UART_InitStruct);

  UART_ITConfig(UART1, UART_IT_RXFI, ENABLE);
  /*开启UART1的收发功能*/
  UART_Cmd(UART1, ENABLE);

  //	串口默认只使能接收中断
  NVIC_InitStruct.NVIC_IRQChannel = UART1_IRQn;
  NVIC_InitStruct.NVIC_IRQChannelCmd = ENABLE;
  NVIC_InitStruct.NVIC_IRQChannelPriority = 0;
  NVIC_Init(&NVIC_InitStruct);
#endif
#else
  /* 配置UART管脚的复用功能 */
  GPIO_DigitalRemapConfig(AFIOD, GPIO_Pin_5, AFIO_AF_0, ENABLE); // PD5 TX0
  //	GPIO_DigitalRemapConfig(AFIOD, GPIO_Pin_6, AFIO_AF_0,ENABLE);	//PD6
  // RX0

  /*初始化UART0*/
  UART_InitStruct.UART_BaudRate = 3000000;
  UART_InitStruct.UART_WordLengthAndParity = UART_WordLengthAndParity_8D;
  UART_InitStruct.UART_StopBitLength = UART_StopBitLength_1;
  UART_InitStruct.UART_ParityMode = UART_ParityMode_Even;
  UART_InitStruct.UART_Receiver = UART_Receiver_Disable;
  UART_InitStruct.UART_LoopbackMode = UART_LoopbackMode_Disable;
  UART_Init(UART0, &UART_InitStruct);

  /*开启UART0的收发功能*/
  UART_Cmd(UART0, ENABLE);

  //	串口默认只使能接收中断
  NVIC_InitStruct.NVIC_IRQChannel = UART0_IRQn;
  NVIC_InitStruct.NVIC_IRQChannelCmd = ENABLE;
  NVIC_InitStruct.NVIC_IRQChannelPriority = 3;
  NVIC_Init(&NVIC_InitStruct);
#endif
}
#else
void UART_Config(void)
{
  ////	UART_InitTypeDef  UART_InitStruct;
  ////	NVIC_InitTypeDef  NVIC_InitStruct;
  ////	/* 配置UART管脚的复用功能 */
  ////	GPIO_DigitalRemapConfig(AFIOD, GPIO_Pin_5, AFIO_AF_0,ENABLE);
  /////PD5 TX0
  //////	GPIO_DigitalRemapConfig(AFIOD, GPIO_Pin_6, AFIO_AF_0,ENABLE);	//PD6
  /// RX0

  ////	/*初始化UART0*/
  ////	UART_InitStruct.UART_BaudRate = 3000000;
  ////	UART_InitStruct.UART_WordLengthAndParity = UART_WordLengthAndParity_8D;
  ////	UART_InitStruct.UART_StopBitLength = UART_StopBitLength_1;
  ////	UART_InitStruct.UART_ParityMode = UART_ParityMode_Even;
  ////	UART_InitStruct.UART_Receiver=UART_Receiver_Disable;
  ////	UART_InitStruct.UART_LoopbackMode=UART_LoopbackMode_Disable;
  ////	UART_Init(UART0, &UART_InitStruct);

  ////	/*开启UART0的收发功能*/
  ////	UART_Cmd(UART0, ENABLE);

  ////	串口默认只使能接收中断
  //	NVIC_InitStruct.NVIC_IRQChannel = UART0_IRQn;
  //	NVIC_InitStruct.NVIC_IRQChannelCmd = ENABLE;
  //	NVIC_InitStruct.NVIC_IRQChannelPriority = 3;
  //	NVIC_Init(&NVIC_InitStruct);
}
#endif
/****************************************************************************************************************************
 *Function:	Analog_GPIO_Config
 *Description:	配置OPA引脚
 *Input:		无
 *Return:		无
 ****************************************************************************************************************************/

void Analog_GPIO_Config(void)
{
  GPIO_AnalogRemapConfig(AFIOD, GPIO_Pin_4, ENABLE); // PD4复用为ADC通道 AN4 -- VBUS
  GPIO_AnalogRemapConfig(AFIOC, GPIO_Pin_6, ENABLE); // PC6复用为ADC通道 AN8 -- W相电流
  GPIO_AnalogRemapConfig(AFIOA, GPIO_Pin_1, ENABLE); // PA1复用为ADC通道 AN1 -- U相电流
  GPIO_AnalogRemapConfig(AFIOA, GPIO_Pin_2, ENABLE); // PA2复用为ADC通道 AN0 -- V相电流
}
/****************************************************************************************************************************
 *Function:	app_ADC_Init
 *Description:	配置ADC模块工作模式
 *Input:		无
 *Return:		无
 ****************************************************************************************************************************/
void app_ADC_Init(void)
{
  ADC_InitTypeDef ADC_InitStruct;
  //  NVIC_InitTypeDef NVIC_InitStruct;

  ADC_StructInit(&ADC_InitStruct);
  ADC_InitStruct.ADC_Prescaler = 1;          // ADC二分频，48/2=24 MHz
  ADC_InitStruct.ADC_Mode = ADC_Mode_Single; // 单次转换模式
  ADC_InitStruct.ADC_TriggerSource = ADC_TriggerSource_Timer;
  ADC_InitStruct.ADC_TimerTriggerSource =
      ADC_TimerTriggerSource_TIM1ADC;         // 定时源触发选择TIM0事件
  ADC_InitStruct.ADC_Align = ADC_Align_Right; // 右对齐
  ADC_InitStruct.ADC_Channel = ADC_Channel_0; // 通道0,PA2
  ADC_InitStruct.ADC_ReferencePositive =
      ADC_ReferencePositive_BG2v0; // 选择内部2V作为正端参考电平
  ADC_InitStruct.ADC_BGVoltage = ADC_BGVoltage_BG1v2;

  ADC_Init(ADC, &ADC_InitStruct);
  ADC->BGCR |= 0x1000; // BG2V0 使能
  ADC_SampleTimeConfig(ADC, 3);

  ADC_ScanChannelConfig(ADC, ADC_Channel_8, 0);
  ADC_ScanChannelConfig(ADC, ADC_Channel_0, 1);
  ADC_ScanChannelConfig(ADC, ADC_Channel_1, 2);

  ADC_ScanChannelConfig(ADC, ADC_Channel_4, 3);
  ADC_ScanChannelNumberConfig(ADC, 4);
  ADC_ScanCmd(ADC, ENABLE);

  //	/*使能ADC的NVIC控制器*/
  //  NVIC_InitStruct.NVIC_IRQChannel = ADC_IRQn;
  //	NVIC_InitStruct.NVIC_IRQChannelCmd = ENABLE;
  //	NVIC_InitStruct.NVIC_IRQChannelPriority = 0x00;
  //	NVIC_Init(&NVIC_InitStruct);
  //
  //	ADC_ITConfig(ADC,ADC_IT_EOS,ENABLE);
  ADC_Cmd(ADC, ENABLE); // 启动ADC外设功能
  while (!ADC_GetFlagStatus(ADC, ADC_FLAG_RDY))
    ; // 等待ADC启动完成
}
/****************************************************************************************************************************
 *Function:	ADC_SetTrigSource_TimMode
 *Description:	配置ADC模块由TIM1事件触发
 *Input:		无
 *Return:		无
 ****************************************************************************************************************************/
// void ADC_SetTrigSource_TimMode(void)
//{
//	ADC->CR1 &= 0xFFFFFFF3;
//	ADC->CR1 |= ADC_TriggerSource_Timer;
//}
/****************************************************************************************************************************
 *Function:	PWM_FGPin_Config
 *Description:	配置速度反馈信号PWM输出模式
 *Input:		  无
 *Return:		无
 ****************************************************************************************************************************/
void PWM_FGPin_Config(void)
{
  //////	/*周期匹配寄存器,累计MR0+1个频率后产生一个更新或者中断*/
  //////	TimeBaseInit.CounterReload = 10000 - 1;
  //////	/* 驱动CNT计数器的时钟 = Fcksys/(psc+1)*/
  //////	TimeBaseInit.Prescaler = 239;
  //////	/*计数器计数模式，设置为向上计数*/
  //////	TimeBaseInit.CounterMode = PWM_CNT_MODE_UP;
  //////	/*交替计数模式 --  关闭*/
  //////	TimeBaseInit.CounterDirRv_EN = PWM_CounterDirRv_DIS;
  //////	/*初始化定时器*/
  //////	PMW_TimeBaseInit(PWM0, &TimeBaseInit);
  //////
  //////
  //////  /* 配置为PWM输出通道为2通道*/
  //////	OutInit.Channel =PWM_CH_2;
  //////  /*
  /// 配置为PWM输出模式：TC计数器的值大于占空比匹配寄存器值，则输出低电平，互补通道则相反*/
  //////	OutInit.OutputMode = NO_OUTPUT;
  //////	 /* 配置互补输出使能*/
  //////	OutInit.ControlN = PWM_CHNCTL_DISABLE;
  //////	/* 互补输出死区时间*/
  //////	OutInit.DeathTime = 0;
  //////	/*
  /// 设置PWM空闲时候的输出电平状态，包括刹车时候以及PWM未使能之前的输出电平状态，刹车后互补通道电平输出仍然互补*/
  //////	OutInit.IdleState = PWM_IDLE_LOW;
  //////  /* 配置PWM输出的占空比 P = (ADVANCE_TIM_PULSE+1) /
  ///(ADVANCE_TIM_PERIOD+1)*/
  //////	OutInit.CompareValue = 5000;
  //////	/*初始化PWM输出*/
  //////	PWM_OutputInit(PWM0, &OutInit);

  //////	OutInit.Channel =PWM_CH_3;
  ////*设置PWM-ch2*/
  //////	PWM_OutputInit(PWM0, &OutInit);
  //////
  //////	OutInit.Channel =PWM_CH_4;
  ////*设置PWM-ch2*/
  //////	PWM_OutputInit(PWM0, &OutInit);
  //////
  //////	OutInit.Channel =PWM_CH_2;
  ////*设置PWM-ch2*/
  //////	//OutInit.OutputMode = COMPAER_MODE1;
  /////模式1输出PWM波形
  //////	PWM_OutputInit(PWM0, &OutInit);
  //////
  //////	/*使能PWM计数器*/
  //////	PWM_Cmd(PWM0, ENABLE);
  //////	PWM0->CMR = 0; //关闭PWM-CH2输出。
  // CMSDK_PB->DATA &= 0xFFDF;		//PB5输出0
}

/**
 * @brief  初始化PWM管脚
 * @param  None
 * @retval None
 */
void PWM_GPIO_Config(void)
{
  GPIO_DigitalRemapConfig(PWM1_CHUP_GPIO_Port, PWM1_CHUP_Pin, AFIO_AF_2, ENABLE);
  GPIO_DigitalRemapConfig(PWM1_CHVP_GPIO_Port, PWM1_CHVP_Pin, AFIO_AF_2, ENABLE);
  GPIO_DigitalRemapConfig(PWM1_CHWP_GPIO_Port, PWM1_CHWP_Pin, AFIO_AF_2, ENABLE);

  GPIO_DigitalRemapConfig(PWM1_CHUN_GPIO_Port, PWM1_CHUN_Pin, AFIO_AF_2, ENABLE);
  GPIO_DigitalRemapConfig(PWM1_CHVN_GPIO_Port, PWM1_CHVN_Pin, AFIO_AF_1, ENABLE);
  GPIO_DigitalRemapConfig(PWM1_CHWN_GPIO_Port, PWM1_CHWN_Pin, AFIO_AF_1, ENABLE);

  //	/*
  // 配置PA6内部下拉,如果按键按下，那么配置为上拉（高电平刹车）进行刹车插座*/
  //  GPIO_PullUpConfig(PWM1_BKIN_GPIO_Port, PWM1_BKIN_Pin, ENABLE);
}
/****************************************************************************************************************************
 *Function:	PWM_Init()
 *Description:	3路互补PWM输出配置
 *Input:		  无
 *Return:		无
 ****************************************************************************************************************************/
void PWM_Init(void)
{
  PWM_TimeBaseInitTypeDef TimeBaseInit;
  PWM_OCInitTypeDef OutInit;
  PWM_BDTRInitTypeDef BdtrInit;
  NVIC_InitTypeDef NVIC_InitStruct;

  PWM_TimeBaseStructInit(&TimeBaseInit);
  PWM_BDTRStructInit(&BdtrInit, ADVANCE_TIM_DeadTime);
  PWM_OCStructInit(&OutInit);

  /*周期匹配寄存器,累计MR0+1个频率后产生一个更新或者中断*/
  TimeBaseInit.PWM_AutoReloadValue = ADVANCE_TIM_PERIOD;
  /* 驱动CNT计数器的时钟 = Fcksys/(psc+1)*/
  TimeBaseInit.PWM_Prescaler = ADVANCE_TIM_PSC;
  /*计数器计数模式，设置为向上计数*/
  TimeBaseInit.PWM_Direction = PWM_Direction_Up;
  /*交替计数模式 -- 生成中间对齐模式的3路互补PWM信号*/
  TimeBaseInit.PWM_CenterAlignedMode = PWM_CenterAlignedMode_Enable;
  /*初始化定时器*/
  PWM_TimeBaseInit(TIM1, &TimeBaseInit);

  /*刹车及互补通道死区控制*/
  // 开始时禁止刹车控制.比较器0输出为刹车信号源
  BdtrInit.PWM_BreakSource = 0;
  /* 互补输出死区时间*/
  PWM_BDTRInit(TIM1, &BdtrInit);

  /* 配置为PWM输出通道为2通道*/
  OutInit.PWM_Channel = PWM_Channel_2;
  /* 配置为PWM输出模式：TC计数器的值大于占空比匹配寄存器值，则输出低电平，互补通道则相反*/
  OutInit.PWM_OCMode = TIM_OCMode_PWM2;
  /* 配置输出和互补输出 */
  OutInit.PWM_OCNOutput = PWM_OCNOutput_Enable;
  OutInit.PWM_OCOutput = PWM_OCOutput_Enable;
  /* 设置PWM空闲时候的输出电平状态 */
  OutInit.PWM_OCIdleState = PWM_OCIdleState_High;
  OutInit.PWM_OCNIdleState = PWM_OCNIdleState_Low;
  /* 配置PWM输出的占空比 P = (ADVANCE_TIM_PULSE+1) / (ADVANCE_TIM_PERIOD+1)*/
  OutInit.PWM_OCValue = PWM_CH_DUTY_CYCLE;
  /* 配置PWM比较输出极性:
   * 设置PWM输出极性，P端高电平为有效电平，N端低电平为有效电平*/
  OutInit.PWM_OCPolarity = PWM_OCPolarity_High;
  OutInit.PWM_OCNPolarity = PWM_OCNPolarity_Low;
  PWM_OCInit(TIM1, &OutInit);

  OutInit.PWM_OCValue = PWM_CH_DUTY_CYCLE;
  OutInit.PWM_Channel = PWM_Channel_3; /*设置PWM-ch3*/
  PWM_OCInit(TIM1, &OutInit);
  OutInit.PWM_OCValue = PWM_CH_DUTY_CYCLE;
  OutInit.PWM_Channel = PWM_Channel_4; /*设置PWM-ch4*/
  PWM_OCInit(TIM1, &OutInit);

  OutInit.PWM_OCMode = TIM_OCMode_Timing;        // 关闭输出，对于IO用于GPIO
  OutInit.PWM_OCNOutput = PWM_OCNOutput_Disable; // 2P输出禁止
  OutInit.PWM_OCOutput = PWM_OCOutput_Disable;   // 2N输出禁止
  OutInit.PWM_OCValue = PWM_ADC_TRIPPOS;
  OutInit.PWM_Channel = PWM_Channel_1; /*设置PWM-ch4,作为调整AD触发采样通道*/
  PWM_OCInit(TIM1, &OutInit);

  PWM_ADCTrigger(TIM1, PWM_ADCTrigger_OC1UE); // CH1通道计算器下降沿匹配发生时候触发ADC采样
  PWM_SetInterruptAutoreload(TIM1, 0);        // PWM周期溢出累计1次，触发一次中断

#ifdef FG_OUTPUT_ENABLE
  /*使能PWM外设的中断向量控制器*/
  PWM_ITConfig(TIM1, PWM_IT_ARI, ENABLE); // 使能PWM周期溢出中断
  NVIC_InitStruct.NVIC_IRQChannel = TIM1_IRQn;
  NVIC_InitStruct.NVIC_IRQChannelCmd = ENABLE;
  NVIC_InitStruct.NVIC_IRQChannelPriority = 0x00;
  NVIC_Init(&NVIC_InitStruct);
#endif
  /*使能ADC的NVIC控制器*/
  NVIC_InitStruct.NVIC_IRQChannel = ADC_IRQn;
  NVIC_InitStruct.NVIC_IRQChannelCmd = ENABLE;
  NVIC_InitStruct.NVIC_IRQChannelPriority = 0x01;
  NVIC_Init(&NVIC_InitStruct);

  ADC_ITConfig(ADC, ADC_IT_EOS, ENABLE);
}
/****************************************************************************************************************************
 *Function:	FG_PIN_Init()
 *Description:	FG引脚工作模式
 *Input:		  无
 *Return:		无
 ****************************************************************************************************************************/
void PWM_HwBreak_Init(void)
{
  //	NVIC_InitTypeDef		NVIC_InitStruct;
  //	PWM_BDTRInitTypeDef pwmBdtrInit;
  //	PWM_BDTRStructInit(&pwmBdtrInit);
  //	//PA6,PWM1- BREAK： PWM刹车输入信号引脚复用
  ////	GPIO_DigitalRemapConfig(PWM1_BKIN_GPIO_Port, PWM1_BKIN_Pin,
  /// AFIO_AF_1,ENABLE);
  //
  //	pwmBdtrInit.PWM_BreakPolarity = PWM_BreakPolarity_High;
  ////高电平为有效刹车信号 	pwmBdtrInit.PWM_BreakSource = PWM_BreakSource_CMP0;
  ////刹车信号输入为内部比较器CMP0输出 	pwmBdtrInit.PWM_BreakInputControl =
  // PWM_BreakInput_TIMIdle;
  ////刹车事件到来，3路互补PWM均被强制输出空闲状态电平：0
  //	PWM_BDTRInit(TIM1,&pwmBdtrInit);
  //	PWM_ITConfig(TIM1,PWM_IT_BKI,ENABLE);
  ////使能PWM周期溢出中断，使用PWM1_CH0产生中断，FOC中断
  //	/*使能PWM外设的中断向量控制器*/
  //	NVIC_InitStruct.NVIC_IRQChannel 	= TIM1_IRQn;
  //	NVIC_InitStruct.NVIC_IRQChannelCmd 	= ENABLE;
  //	NVIC_InitStruct.NVIC_IRQChannelPriority = 0x00;
  //	NVIC_Init(&NVIC_InitStruct);
}
/****************************************************************************************************************************
 *Function:	    TIMER2_Mode_Config
 *Description:	  配置TIM3  -- 配置为5毫秒中断一次
 *Input:		      无
 *Return:		    无
 ****************************************************************************************************************************/
void TIMER2_Mode_Config(void)
{
  NVIC_InitTypeDef NVIC_InitStruct; // 定义一个NVIC_InitTypeDef类型的结构体
  TIM_TimeBaseInitTypeDef
      TIM_TimeBaseInitStruct; // 定义一个NVIC_InitTypeDef类型的结构体

  TIM_TimeBaseInitStruct.TIM_Prescaler = 47;               // 1us
  TIM_TimeBaseInitStruct.TIM_AutoReload = 2000;            // 2ms
  TIM_TimeBaseInitStruct.TIM_Direction = TIM_Direction_Up; // 向上计数
  TIM_TimeBaseInit(TIM2, &TIM_TimeBaseInitStruct);         // 初始化TIM2

  TIM_ITConfig(TIM2, TIM_IT_ARI, ENABLE); // 定时中断初始化

  NVIC_InitStruct.NVIC_IRQChannel = TIM2_IRQn;    // 定时中断源设置
  NVIC_InitStruct.NVIC_IRQChannelPriority = 0x02; // 中断优先级设置
  NVIC_InitStruct.NVIC_IRQChannelCmd = ENABLE;    // 使能NVIC控制器
  NVIC_Init(&NVIC_InitStruct);                    // 初始化NVIC

  TIM_Cmd(TIM2, ENABLE); // 开启TIM2
}
/*****************************************************************************************************************************/
/*****************************************************************************************************************************/
#ifdef HW_USED_IRDECODE
void TIMER3_Mode_Config(void)
{
  TIM_TimeBaseInitTypeDef
      TIM_TimeBaseInitStruct; // 定义一个NVIC_InitTypeDef类型的结构体

  TIM_TimeBaseInitStruct.TIM_Prescaler = 479;              // 10us
  TIM_TimeBaseInitStruct.TIM_AutoReload = 0xFFFF;          // 5ms
  TIM_TimeBaseInitStruct.TIM_Direction = TIM_Direction_Up; // 向上计数
  TIM_TimeBaseInit(TIM3, &TIM_TimeBaseInitStruct);         // 初始化TIM3

  TIM_Cmd(TIM3, ENABLE); // 开启TIM3
}

void IRInput_GPIO_Config(void)
{
  NVIC_InitTypeDef NVIC_InitStruct;
  GPIO_InitTypeDef GPIO_InitStructure;

  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_In;
  GPIO_InitStructure.GPIO_Pull = GPIO_Pull_Up;
  GPIO_InitStructure.GPIO_Pin = GPIO_Pin_6; // IR INPUT PIN
  GPIO_Init(GPIOD, &GPIO_InitStructure);

  EXTI_ITConfig(EXTID, EXTI_IT_6, ENABLE);
  EXTI_TriggerTypeConfig(EXTID, EXTI_Pin_6, EXTI_Trigger_RisingFalling);
  GPIOD->CSS |= 0x40;
  NVIC_InitStruct.NVIC_IRQChannel = EXTID_IRQn;   //
  NVIC_InitStruct.NVIC_IRQChannelPriority = 0x00; //
  NVIC_InitStruct.NVIC_IRQChannelCmd = ENABLE;    //
  NVIC_Init(&NVIC_InitStruct);
  EXTI_ClearFlag(EXTID, EXTI_FLAG_6);
}
#endif
/*****************************************************************************************************************************/
#ifdef HW_USED_433DECODE
void TIMER3_Mode_Config(void)
{
  TIM_TimeBaseInitTypeDef
      TIM_TimeBaseInitStruct; // 定义一个NVIC_InitTypeDef类型的结构体

  TIM_TimeBaseInitStruct.TIM_Prescaler = 479;              // 10us
  TIM_TimeBaseInitStruct.TIM_AutoReload = 1000;            // 10ms
  TIM_TimeBaseInitStruct.TIM_Direction = TIM_Direction_Up; // 向上计数
  TIM_TimeBaseInit(TIM3, &TIM_TimeBaseInitStruct);         // 初始化TIM3

  TIM_Cmd(TIM3, ENABLE); // 开启TIM3
}

void HF433Input_GPIO_Config(void)
{
  NVIC_InitTypeDef NVIC_InitStruct;
  GPIO_InitTypeDef GPIO_InitStructure;

  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_In;
  GPIO_InitStructure.GPIO_Pull = GPIO_Pull_Up;
  GPIO_InitStructure.GPIO_Pin = GPIO_Pin_4; // 433/315 INPUT PIN
  GPIO_Init(GPIOB, &GPIO_InitStructure);

  EXTI_ITConfig(EXTIB, EXTI_IT_4, ENABLE);
  EXTI_TriggerTypeConfig(EXTIB, EXTI_Pin_4, EXTI_Trigger_RisingFalling);
  GPIOB->CSS |= 0x10;
  NVIC_InitStruct.NVIC_IRQChannel = EXTIB_IRQn;   //
  NVIC_InitStruct.NVIC_IRQChannelPriority = 0x00; //
  NVIC_InitStruct.NVIC_IRQChannelCmd = ENABLE;    //
  NVIC_Init(&NVIC_InitStruct);
  EXTI_ClearFlag(EXTIB, EXTI_FLAG_4);
}
#endif
/*****************************************************************************************************************************/
void PTMC_BldcHw_Init(void)
{
  GPIO_Config();
  Analog_GPIO_Config();
  app_ADC_Init();
  PWM_GPIO_Config();
  PWM_Init();
  TIMER2_Mode_Config();
#ifdef HW_USED_IRDECODE
  TIMER3_Mode_Config();
  IRInput_GPIO_Config();
#endif
#ifdef HW_USED_433DECODE
  TIMER3_Mode_Config();
  HF433Input_GPIO_Config();
#endif
}
/*****************************************************************************************************************************/
/*************************************************************************************************/
/*************************************************************************************************/
/************************ (C) COPYRIGHT PENGPAI Microelectronics *****END OF
 * FILE****/
/*****************************************************************************************************************************/
/*****************************************************************************************************************************/
/*****************************************************************************************************************************/
/*****************************************************************************************************************************/
