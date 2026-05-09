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

int main (void)
{
	UART_Driver();
	IMMC_WriteWord(0x00002000,0xAAAAAAAA);//主程序区写
	IMMC_WriteWord(0x00002004,0xBBBBBBBB);//主程序区写
	IMMC_WriteWord(0x00004000,0xCC);//EEPROM区写
	IMMC_WriteWord(0x00004004,0xDD);//EEPROM区写

	printf("主程序区0x00002000:%X\r\n",IMMC_ReadWord(0x00002000));
	printf("主程序区0x00002004:%X\r\n",IMMC_ReadWord(0x00002004));
	printf("EEPROM区0x00004000: %X\r\n",IMMC_ReadByte(0x00004000));
	printf("EEPROM区0x00004004:%X\r\n",IMMC_ReadByte(0x00004004));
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
