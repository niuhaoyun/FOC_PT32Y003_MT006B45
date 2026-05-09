/******************************************************************************
  * @Example IWDG
  * @author  应用开发团队
  * @version V1.5.0
  * @date    2023/9/1
  * @brief   配置看门狗，若不喂狗，程序连续打印"等待喂狗……若取消喂狗，则此信息由于系统复位将重复产生"，若喂狗，程序只打印一次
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

/**
* @brief 配置UART的复用引脚
* @param 无
* @retval 无
*/
void UART_GPIO_Config(void)
{
	/* 配置UART管脚的复用功能 */
	GPIO_DigitalRemapConfig(AFIOD, GPIO_Pin_5, AFIO_AF_0,ENABLE);	//PD5 TX
	GPIO_DigitalRemapConfig(AFIOD, GPIO_Pin_6, AFIO_AF_0,ENABLE);	//PD6 RX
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

/**
* @brief IWDG驱动函数
* @param 无
* @retval 无
*/
void IWDG_Driver(u32 rlv)
{	
	WDG_LockCmd(IWDG, DISABLE);	//解锁IWDG寄存器
	WDG_SetReload(IWDG, rlv);   //设置重装载寄存器值
	WDG_ReloadCounter(IWDG);	//喂狗(重载计数器)
  WDG_ResetCmd(IWDG, ENABLE);	//看门狗复位使能
	WDG_Cmd(IWDG, ENABLE);		//使能IWDG
	WDG_LockCmd(IWDG, ENABLE);	//锁住IWDG寄存器
}

/**
* @brief IWDG喂狗函数
* @param 无
* @retval 无
*/
void IWDG_Feed(void)
{
	WDG_LockCmd(IWDG, DISABLE);	//解锁IWDG寄存器
	WDG_ReloadCounter(IWDG);	//喂狗(重载计数器)
	WDG_LockCmd(IWDG, ENABLE);	//锁住IWDG寄存器	
}

int main (void)
{
	UART_Driver();
	IWDG_Driver(32768);	//timeout=1s	
	printf("等待喂狗……若取消喂狗，则此信息由于系统复位将重复产生\r\n");
	while(1)
	{
		IWDG_Feed();//喂狗，若取消喂狗，系统将定时复位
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
