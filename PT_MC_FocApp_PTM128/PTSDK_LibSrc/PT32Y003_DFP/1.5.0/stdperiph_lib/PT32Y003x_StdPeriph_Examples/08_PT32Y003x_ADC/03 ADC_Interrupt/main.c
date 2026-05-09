  /******************************************************************************
  * @Example ADC_Interrupt
  * @author  应用开发团队
  * @version V1.5.0
  * @date    2023/9/1
  * @brief   开启ADC转换完成中断，进入中断打印"Trigger ADC interrupt !"并将标志位置1，若标志位为1，打印此次转换数值
  *          
  ******************************************************************************
  * @attention	串口特性为：波特率9600，1位停止位，无奇偶校验
  *							
  * 当前的固件仅供指导, 目的是向客户提供有关其产品的编码信息,以节省他们的时间。
  * 对于因此类固件的内容/或客户使用其中包含的编码信息而引起的任何索赔, * Pai-IC 不对任何直接， 间接或继发的损害负责。
  *
  * (C) 版权所有 Pai-IC Microelectronics
  *****************************************************************************/
	
#include "PT32Y003x.h"

void Software_Delay(void)//软件延时
{
	u8 i, j,x;
	for(i=0; i<200; i++)
		for(j=0; j<200; j++)
			for(x=0; x<20; x++);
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
*Return:		无
*Others:
			该函数负责初始化UART模块的工作及其工作方式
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

/*******************************************************************************
*Function:	ADC_GPIO_Config
*Description:	配置ADC引脚
*Input:		无
*Return:		无
*Others:
			该函数负责使能ADC模块相关引脚
*******************************************************************************/
void ADC_GPIO_Config(void)
{
	GPIO_AnalogRemapConfig(AFIOC, GPIO_Pin_4, ENABLE);		//PC4复用为ADC通道
}

/*******************************************************************************
*Function:	ADC_Mode_Config
*Description:	配置ADC
*Input:		无
*Return:		无
*Others:
			该函数负责初始化ADC模块的工作及其工作方式
*******************************************************************************/
void ADC_Mode_Config(void)
{
	ADC_InitTypeDef  ADC_InitStruct;
  NVIC_InitTypeDef NVIC_InitStruct;
	ADC_StructInit(&ADC_InitStruct);
	ADC_InitStruct.ADC_Prescaler = 48;						 
	ADC_InitStruct.ADC_Mode = ADC_Mode_Single;						//单次转换模式
	ADC_InitStruct.ADC_TriggerSource = ADC_TriggerSource_Software;
	ADC_InitStruct.ADC_TimerTriggerSource=ADC_TimerTriggerSource_TIM1ADC;						//定时源触发选择TIM0事件
	ADC_InitStruct.ADC_Align = ADC_Align_Right;					//右对齐
	ADC_InitStruct.ADC_Channel=ADC_Channel_7;						//通道7,PC4
	ADC_InitStruct.ADC_ReferencePositive= ADC_ReferencePositive_VDD;	//选择VDDA作为正端参考电平
	ADC_InitStruct.ADC_BGVoltage=ADC_BGVoltage_BG1v2;
	ADC_Init(ADC, &ADC_InitStruct);
    	
	/*使能ADC的NVIC控制器*/
  NVIC_InitStruct.NVIC_IRQChannel = ADC_IRQn;
	NVIC_InitStruct.NVIC_IRQChannelCmd = ENABLE;
	NVIC_InitStruct.NVIC_IRQChannelPriority = 0x00;
	NVIC_Init(&NVIC_InitStruct);
	
	ADC_ITConfig(ADC,ADC_IT_EOC,ENABLE);
}

/*******************************************************************************
*Function:	ADC_Driver
*Description:	ADC模块驱动函数
*Input:		无
*Return:		无
*Others:
*******************************************************************************/
void ADC_Driver(void)
{	
	ADC_GPIO_Config();
	ADC_Mode_Config();
}

s16 Tx_Index = 0;
u8 Conversion_flag = 0;
int main (void)
{
	UART_Driver();
	ADC_Driver();
	ADC_Cmd(ADC, ENABLE);		//启动ADC外设功能
	while(!ADC_GetFlagStatus(ADC, ADC_FLAG_RDY));	//等待ADC启动完成
	while(1)
	{		
		ADC_StartOfConversion(ADC);	//启动转换
		//转换完成触发中断，程序将跳转至ADC中断服务函数，见PT32Y003_it.c文件		
		while(!Conversion_flag);
		Conversion_flag = 0;		
		printf("ADC Value:0x%04x\r\n",Tx_Index);
    Software_Delay();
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


