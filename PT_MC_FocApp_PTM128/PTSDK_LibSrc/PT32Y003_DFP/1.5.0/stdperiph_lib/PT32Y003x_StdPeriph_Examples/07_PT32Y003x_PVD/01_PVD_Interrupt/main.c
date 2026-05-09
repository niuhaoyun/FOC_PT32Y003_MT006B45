/******************************************************************************
  * @Example PVD
  * @author  应用开发团队
  * @version V1.5.0
  * @date    2023/9/1
  * @brief  当外部电源<=3.5时，触发电源低电压事件"PVD"，进入中断、置位例程自定义标志并拉低PD4，LED灯点亮。
  *         直到电源>=3.6V，PVD退出中断，并拉高PD4，LED灯熄灭。           
  ******************************************************************************
  * @attention	串口特性为：波特率9600，1位停止位，奇校验
  *  使用该例程：
  *  需要将外设供电跳线接上
  *
  * 当前的固件仅供指导, 目的是向客户提供有关其产品的编码信息,以节省他们的时间。
  * 对于因此类固件的内容/或客户使用其中包含的编码信息而引起的任何索赔, * Pai-IC 不对任何直接， 间接或继发的损害负责。
  *
  * (C) 版权所有 Pai-IC Microelectronics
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

void GPIO_Driver(void)
{
	GPIO_InitTypeDef GPIO_InitStructure;	//定义一个GPIO_InitTypeDef类型的结构体
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_4;	//选择要控制的GPIO引脚
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OutPP;		//设置引脚模式为通用推挽输出
	GPIO_InitStructure.GPIO_Pull = GPIO_Pull_NoPull;	//无偏置
	GPIO_Init(GPIOD, &GPIO_InitStructure);	//调用库函数，初始化GPIO
	GPIO_SetBits(GPIOD, GPIO_Pin_4);			//调用库函数，设置GPIO状态
}

/*******************************************************************************
*Function:	PVD_Int_Driver
*Description:	PVD模块驱动函数
*Input:		无
*Return:		无
*Others:
*******************************************************************************/
void PVD_Int_Driver(void)
{
	RCC_ClearFlag(RCC_FLAG_POR);
	RCC_ClearFlag(RCC_FLAG_PVD);
	RCC_ResetConfig(RCC_ResetEnable_PDRE,DISABLE);
	
	NVIC_EnableIRQ(PVD_IRQn);
	PWR_PVDLevelConfig(PWR_PVDLevel_6);//PVD阈值为3.5V
	PWR_PVDCmd(ENABLE);				//PVD使能
}

uint8_t PVD_Flag=0;
int main (void)
{
	GPIO_Driver();
	PVD_Int_Driver();
	while(1)
	{
		if(PVD_Flag==1)
		{
			PVD_Flag=0;
			GPIO_SetBits(GPIOD, GPIO_Pin_4);			//high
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
	printf("Wrong parameters value: file %s on line %d\r\n", file, line);
	/* Infinite loop */
	while (1)
	{
	}
}
#endif


