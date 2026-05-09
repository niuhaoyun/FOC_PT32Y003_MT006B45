/******************************************************************************
  * @Example I2C
  * @author  应用开发团队
  * @version V1.5.0
  * @date    2023/9/1
  * @brief   使用I2C对板载eeprom写入并读出数据，使用串口输出相关信息
  *          
  ******************************************************************************
  * @attention	串口特性为：波特率9600，1位停止位，无奇偶校验							
  * 使用该例程：
  *  需要将外设供电跳线接上
  *  
  * 当前的固件仅供指导, 目的是向客户提供有关其产品的编码信息,以节省他们的时间。
  * 对于因此类固件的内容/或客户使用其中包含的编码信息而引起的任何索赔, * Pai-IC 不对任何直接， 间接或继发的损害负责。
  *
  * (C) 版权所有 Pai-IC Microelectronics
  *
  *****************************************************************************/
	
#include "PT32Y003x.h"


void Software_Delay(u32 val)//延时函数
{
    while(val)
    {
        val--;
    }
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

void I2C_GPIO_Config(void)
{
	/* 配置I2C管脚的复用功能 */
	GPIO_DigitalRemapConfig(AFIOB, GPIO_Pin_5, AFIO_AF_0,ENABLE);	//PB5 I2C SDA
	GPIO_DigitalRemapConfig(AFIOB, GPIO_Pin_4, AFIO_AF_0,ENABLE);	//PB4 I2C SCL
}
void I2C_Driver(void)
{  
	I2C_InitTypeDef I2C_InitStruct;
	I2C_InitStruct.I2C_Acknowledge = I2C_Acknowledge_Disable;
	I2C_InitStruct.I2C_Broadcast = I2C_Broadcast_Disable;
	I2C_InitStruct.I2C_OwnAddress = 0x00;
	I2C_InitStruct.I2C_Prescaler = 479;
	I2C_Init(I2C0,&I2C_InitStruct);   
}

/**
* @brief IIC写函数
* @param pBuffer：需要写入的数据
* @param WriteAddr：从机地址
* @param NumByteToWrite：需要写入的数据长度
* @retval 无
*/
void I2C_EE_Write(uint8_t* pBuffer, unsigned int WriteAddr,uint16_t DeviceAddr, uint16_t data_size)
{
	int i;
/******************等待从机ready***************/		
	I2C_GenerateEvent(I2C0,I2C_Event_Start,DISABLE);
	I2C0->CCR |= I2C_CCR_SI | I2C_CCR_ACK;
	I2C_Cmd(I2C0,DISABLE);
	I2C_Cmd(I2C0,ENABLE);
	I2C_GenerateEvent(I2C0,I2C_Event_Start,ENABLE);	
	while(I2C_GetFlagStatus(I2C0,I2C_FLAG_StartOk)!= SET);
	I2C_SendAddr(I2C0, DeviceAddr);//器件地址，写
	while(I2C_GetFlagStatus(I2C0,I2C_FLAG_MASGetAckW)!=SET);
	I2C_SendData(I2C0,WriteAddr);//发送要写的字地址
	while(I2C_GetFlagStatus(I2C0,I2C_FLAG_MDSGetAck)!=SET);
	for(i=0;i<data_size;i++)
	{
		I2C_SendData(I2C0, *(pBuffer++));
		while(I2C_GetFlagStatus(I2C0,I2C_FLAG_MDSGetAck) != SET);
	}
	/******************发送停止位***************/
	I2C_GenerateEvent(I2C0,I2C_Event_Stop,ENABLE);	
}

/**
* @brief IIC读函数
* @param pBuffer：读到的数据
* @param ReadAddr：从机地址
* @param NumByteToRead：读到的数据长度
* @retval 无
*/
void I2C_EE_Read(uint8_t* pBuffer,uint16_t ReadAddr, uint16_t DeviceAddr, uint16_t data_size)
{
	int i;
/******************等待从机ready***************/		
	I2C_GenerateEvent(I2C0,I2C_Event_Start,ENABLE);
	while(I2C_GetFlagStatus(I2C0,I2C_FLAG_StartOk)!= SET);
	I2C_SendAddr(I2C0, DeviceAddr);//器件地址，写
	while(I2C_GetFlagStatus(I2C0,I2C_FLAG_MASGetAckW)!=SET);
	I2C_SendData(I2C0,ReadAddr);//发送要读的页地址
	while(I2C_GetFlagStatus(I2C0,I2C_FLAG_MDSGetAck)!=SET);
	I2C_GenerateEvent(I2C0,I2C_Event_Stop,ENABLE);
/******************接收数据***************/		
	I2C_GenerateEvent(I2C0,I2C_Event_Start,ENABLE);
	while(I2C_GetFlagStatus(I2C0,I2C_FLAG_StartOk)!= SET);
	I2C_SendAddr(I2C0, DeviceAddr|0x1);//器件地址，读
	while(I2C_GetFlagStatus(I2C0,I2C_FLAG_MASGetAckR)!=SET);
	for(i=0;i<data_size;i++)
	{
		if(i==(data_size-1))
		{
			I2C0->CCR=I2C_CCR_ACK|I2C_CCR_SI;//主机发送NACK
			while(I2C_GetFlagStatus(I2C0,I2C_FLAG_MDGSendNack) != SET);
			*pBuffer=I2C_ReceiveData(I2C0);
			pBuffer++;
			break;
		}
		I2C0->CCR=I2C_CCR_SI;
		while(I2C_GetFlagStatus(I2C0,I2C_FLAG_MDGSendAck) != SET);
		*pBuffer=I2C_ReceiveData(I2C0);
		pBuffer++;
	}
	/******************发送停止位***************/
	I2C_GenerateEvent(I2C0,I2C_Event_Stop,ENABLE);
}

u8 arry_write[10]={0};
u8 arry_read[10]={0};
int main (void)
{
  int i=0;
	u8 addr=0x0;
	
	UART_Driver();
	I2C_GPIO_Config();
	I2C_Driver();
	for(i=0;i<sizeof(arry_write);i++)
	{
		arry_write[i]=i;
	}
	printf("start to write\r\n");
	I2C_EE_Write(arry_write, addr,0xA0, sizeof(arry_write));

	printf("start to read\r\n");
	I2C_EE_Read(arry_read,addr,0xA0,sizeof(arry_read));

	for(i=0;i<sizeof(arry_read);i++)
	{
		printf("%X	",arry_read[i]);
	}
	printf("\r\n");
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
	printf("Wrong parameters value: file %s on line %d\r\n", file, line);
	/* Infinite loop */
	while (1)
	{
	}
}
#endif


