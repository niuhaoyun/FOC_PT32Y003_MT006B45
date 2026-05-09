/******************************************************************************
  * @Example IMMC
  * @author  应用开发团队
  * @version V1.5.0
  * @date    2023/9/1
  * @brief   往主程序区与EPPROM区写入数据，并读取通过串口打印出来
  *          
  ******************************************************************************
  * @attention	串口特性为：波特率9600，1位停止位，无奇偶校验
  *							
  *
  * 当前的固件仅供指导, 目的是向客户提供有关其产品的编码信息,以节省他们的时间。
  * 对于因此类固件的内容/或客户使用其中包含的编码信息而引起的任何索赔, * Pai-IC 不对任何直接， 间接或继发的损害负责。
  *
  * (C) 版权所有 Pai-IC Microelectronics
  *
  *****************************************************************************/
	
#include "PT32Y003x.h"


void Software_Delay(void)//延时函数
{
	u8 i, j,x;
	for(i=0; i<200; i++)
		for(j=0; j<200; j++)
			for(x=0; x<20; x++);
}

/**
* @brief 配置UART的复用引脚
* @param 无
* @retval 无
*/
void UART_GPIO_Config(void)
{
	/* 配置UART管脚的复用功能 */
	GPIO_DigitalRemapConfig(AFIOD, GPIO_Pin_5, AFIO_AF_0,ENABLE);	//PD5 TX0
	GPIO_DigitalRemapConfig(AFIOD, GPIO_Pin_6, AFIO_AF_0,ENABLE);	//PD6 RX0
}

/**
* @brief 配置UART的工作模式
* @param 无
* @retval 无
*/
void UART_Mode_Config(void)
{
	UART_InitTypeDef  UART_InitStruct;

	/*初始化UART0*/
	UART_InitStruct.UART_BaudRate = 9600;
	UART_InitStruct.UART_WordLengthAndParity = UART_WordLengthAndParity_8D;
	UART_InitStruct.UART_StopBitLength = UART_StopBitLength_1;
	UART_InitStruct.UART_ParityMode = UART_ParityMode_Even;
	UART_InitStruct.UART_Receiver=UART_Receiver_Enable;
	UART_InitStruct.UART_LoopbackMode=UART_LoopbackMode_Disable;
	UART_Init(UART0, &UART_InitStruct);

	/*开启UART0的收发功能*/
	UART_Cmd(UART0, ENABLE);
}

/**
* @brief UART驱动函数
* @param 无
* @retval 无
*/
void UART_Driver(void)
{
	UART_GPIO_Config();
	UART_Mode_Config();
}

void ADC_Mode_Config(void)
{
	ADC_InitTypeDef  ADC_InitStruct;
	ADC_StructInit(&ADC_InitStruct);
	ADC_InitStruct.ADC_Prescaler = 64;						 	
	ADC_InitStruct.ADC_Mode = ADC_Mode_Single;						//单次转换模式
	ADC_InitStruct.ADC_TriggerSource = ADC_TriggerSource_Software;
	ADC_InitStruct.ADC_TimerTriggerSource=ADC_TimerTriggerSource_TIM1ADC;						//定时源触发选择TIM0事件
	ADC_InitStruct.ADC_Align = ADC_Align_Right;					//右对齐
	ADC_InitStruct.ADC_Channel=ADC_Channel_12;						
	ADC_InitStruct.ADC_ReferencePositive= ADC_ReferencePositive_VDD;	//选择VDDA作为正端参考电平
	ADC_InitStruct.ADC_BGVoltage=ADC_BGVoltage_BG1v0;
	ADC_Init(ADC, &ADC_InitStruct);
}

void IMMC_WaitConfig(u8 wait_state)
{
  IMMC ->CR= ((IMMC_Key_MainCode) | (wait_state << 5)) ;
}

s32 Tx_Index = 0;
float volatge = 0;//设置VDD电压变量
int i=0;
u8 wait_value=10;//需要写入的IMMC等待周期值
int main (void)
{
	Software_Delay();
	UART_Driver();
	ADC_Mode_Config();
	printf("正在运行IMMC等待周期配置工程\r\n");
	ADC_ChannelConfig(ADC,ADC_Channel_12);//选择通道12，在芯片内部连到了内部参考电压,具体值由BGS位决定
	ADC_Cmd(ADC, ENABLE);		//启动ADC外设功能
  while(!ADC_GetFlagStatus(ADC, ADC_FLAG_RDY));	//等待ADC启动完成
  
	for(i=0;i<10;i++)
	{		
		ADC_StartOfConversion(ADC);	//启动转换
		while(!ADC_GetFlagStatus(ADC, ADC_FLAG_EOC));		//等待ADC转换完成
		Tx_Index += (s16)ADC_GetConversionValue(ADC);	//获取结果
	}
	Tx_Index/=10;
	volatge=((float)1.0*8192/Tx_Index);
	
	printf("当前供电电压VDD:%.2f\r\n",volatge);
	if(volatge<2.4)
	{
		printf("VDD电压过低，无法完成IMMC配置等待周期操作\r\n");
		while(1);
	}
	else
	{
		printf("正在执行IMMC配置等待周期操作\r\n");
		IMMC_WaitConfig(wait_value);
		printf("执行操作完成\r\n");
	}
	while(1);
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
