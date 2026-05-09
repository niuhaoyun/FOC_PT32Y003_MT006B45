/******************************************************************************
  * @Example SPI
  * @author  应用开发团队
  * @version V1.5.0
  * @date    2023/9/1
  * @brief   使用SPI进行自发自收，使用串口输出相关信息
  *          
  ******************************************************************************
  * @attention	
  *	使用该例程:
  * 使能SPI，将SPI的 MOSI MISO管脚短接，即将PC6与PC7进行短接
  * 从而实现SPI的自发自收，接收结果使用串口输出
  * 串口波特率9600，8位数据位，1位停止位，无校验位
	
	* 当前的固件仅供指导, 目的是向客户提供有关其产品的编码信息,以节省他们的时间。 
  * 对于因此类固件的内容/或客户使用其中包含的编码信息而引起的任何索赔,
  * Pai-IC不对任何直接， 间接或继发的损害负责。
  * 
  * (C) 版权所有Pai-IC Microelectronics  
  ******************************************************************************
  *****************************************************************************/
	
	
#include "PT32Y003x.h"
#include "spi_flash.h"

void Software_Delay(void)//延时函数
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

/*
初始化SPI管脚
*/

void SPI_GPIO_Config(void)
{
	GPIO_DigitalRemapConfig(AFIOA, GPIO_Pin_3, AFIO_AF_1,ENABLE);	//SPI_CS数字功能复用
	GPIO_DigitalRemapConfig(AFIOC, GPIO_Pin_5, AFIO_AF_1,ENABLE);	//SPI_SCK数字功能复用
	GPIO_DigitalRemapConfig(AFIOC, GPIO_Pin_6, AFIO_AF_1,ENABLE);	//SPI_MOSI数字功能复用
	GPIO_DigitalRemapConfig(AFIOC, GPIO_Pin_7, AFIO_AF_1,ENABLE);	//SPI_MISO数字功能复用
}

void SPI_MasterMode_Config(SPI_TypeDef* SPIx)
{
	SPI_InitTypeDef  SPI_InitStructure;						//定义一个SPI_InitTypeDef类型的结构体
	SPI_StructInit(&SPI_InitStructure);						//使用默认值初始化SPI_InitStructure
	
	/* SPI 模式配置 */
  SPI_InitStructure.SPI_MasterSlaveMode=SPI_MasterSlaveMode_Master;//配置为主机模式
  SPI_InitStructure.SPI_DataFrameFormat=SPI_DataFrameFormat_8b;//配置数据帧长度
  SPI_InitStructure.SPI_ClockPolarity=SPI_ClockPolarity_High;//时钟极性，空闲状态时，SCK保持高电平
	SPI_InitStructure.SPI_ClockPhase=SPI_ClockPhase_2Edge;//时钟相位，数据采样从第二个时钟边沿开始
	SPI_InitStructure.SPI_CSS = SPI_CSS_SoftwareControl;				//CS软件控制，默认初始值为高电平
	SPI_InitStructure.SPI_Prescaler = 0;					//SPI时钟分频系数
  SPI_InitStructure.SPI_BaudRate=16;  //SPI波特率预分频 f(sck)=f(pclk)/(SPI_Prescaler*(1+SPI_Prescaler))
	SPI_Init(SPIx, &SPI_InitStructure);						//初始化SPI
	SPI_SoftwareControlCSSConfig(SPIx, SPI_SoftwareControlCSS_High);		//软件片选信号控制：CS输出高电平
	
	SPI_Cmd(SPIx, ENABLE);									//使能SPI
}

int main (void)
{
	u8 i = 0;
	u8 tx_data[5]={1,2,3,4,5};
	u8 rx_data[5]={0};
	
	UART_GPIO_Config();
	UART_Mode_Config();
	SPI_GPIO_Config();
	SPI_MasterMode_Config(SPI0);
	while(i<5)
	{
		while(!SPI_GetFlagStatus(SPI0,SPI_FLAG_TXE));	//发送FIFO为空
		SPI_SendData(SPI0	,tx_data[i]);
		while(!SPI_GetFlagStatus(SPI0,SPI_FLAG_RXNE));	//接收FIFO非空
		rx_data[i] = SPI_ReceiveData(SPI0);			
		i++;
	}
	i=0;
	while(i<5)
	{
		Software_Delay();
		printf("rx_data[%d] = %d \r\n",i,rx_data[i]);		
		i++;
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
