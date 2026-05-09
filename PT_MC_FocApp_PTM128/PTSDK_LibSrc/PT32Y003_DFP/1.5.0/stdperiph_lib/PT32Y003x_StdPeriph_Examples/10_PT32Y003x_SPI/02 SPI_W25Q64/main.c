/******************************************************************************
  * @Example SPI
  * @author  应用开发团队
  * @version V1.5.0
  * @date    2023/9/1
  * @brief   先对板载wq25芯片进行第一次读取，不进行写入；而后写入数据，第二次读出
  *          
  ******************************************************************************
  * @attention	
  *	使用该例程:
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

void FLASH_Init(SPI_TypeDef* SPIx)
{
  SPI_InitTypeDef SPI_InitStruct;
	/*--------------- Reset SPI init structure parameters values -----------------*/
	/* Initialize the SPI_Mode member */
	SPI_InitStruct.SPI_MasterSlaveMode = SPI_MasterSlaveMode_Master;
	/* Initialize the SPI_DataSize member */
	SPI_InitStruct.SPI_DataFrameFormat = SPI_DataFrameFormat_8b;
	/* Initialize the SPI_CPOL member */
	SPI_InitStruct.SPI_ClockPolarity = SPI_ClockPolarity_Low;
	/* Initialize the SPI_CPHA member */
	SPI_InitStruct.SPI_ClockPhase = SPI_ClockPhase_1Edge;
	/* Initialize the SPI_CSS member */
	SPI_InitStruct.SPI_CSS = SPI_CSS_SoftwareControl;
  /* Initialize the SPI_SWCS member */
	SPI_InitStruct.SPI_SoftwareControlCSS = SPI_SoftwareControlCSS_High;
	/* Initialize the SPI_Prescaler member */
	SPI_InitStruct.SPI_Prescaler = 2;
	/* Initialize the SPI_BaudRatePrescaler member */
	SPI_InitStruct.SPI_BaudRate = 20;

	SPI_Init(SPI0,&SPI_InitStruct);
	SPI_Cmd(SPI0,ENABLE);
}

uint8_t FLASH_SendByte(SPI_TypeDef* SPIx,uint8_t byte)
{
	u16 SPITimeout;
	SPITimeout = SPIT_FLAG_TIMEOUT;
  /* 等待发送缓冲区为空，TXE事件 */
	while((SPI0->SR1&SPI_SR1_TXE)==0)
	{
    if((SPITimeout--) == 0)   
		{
			FLASH_ERROR("SPI 等待超时!errorCode = %d",0);
		}
  }
  /* 写入数据寄存器，把要写入的数据写入发送缓冲区 */
  SPI_SendData(SPIx , byte);

	SPITimeout = SPIT_FLAG_TIMEOUT;
  /* 等待接收缓冲区非空，RXNE事件 */
	while((SPI0->SR1&SPI_SR1_RXNE)==0)
	{
    if((SPITimeout--) == 0)   
		{
			FLASH_ERROR("SPI 等待超时!errorCode = %d",1);
		}
   }
  /* 读取数据寄存器，获取接收缓冲区数据 */
  return SPI_ReceiveData(SPIx );
}

uint32_t FLASH_ReadID(SPI_TypeDef* SPIx)
{
  uint32_t Temp = 0, Temp0 = 0, Temp1 = 0, Temp2 = 0;
  /* 开始通讯：CS低电平 */   
	SPI_SoftwareControlCSSConfig(SPIx,SPI_SoftwareControlCSS_Low);
  /* 发送JEDEC指令，读取ID */
  FLASH_SendByte(SPIx,W25X_JedecDeviceID);
  /* 读取一个字节数据 */
  Temp0 = FLASH_SendByte(SPIx,0x00);
  /* 读取一个字节数据 */
  Temp1 = FLASH_SendByte(SPIx,0x00);
  /* 读取一个字节数据 */
  Temp2 = FLASH_SendByte(SPIx,0x00);
 /* 停止通讯：CS高电平 */
  SPI_SoftwareControlCSSConfig(SPIx,SPI_SoftwareControlCSS_High);

  /*把数据组合起来，作为函数的返回值*/
	Temp = (Temp0 << 16) | (Temp1 << 8) | Temp2;
  return Temp;
}

void Flash_ReadByte(SPI_TypeDef* SPIx,u32 addr)
{
	u8 data[10]={0},i;
	/* 开始通讯：CS低电平 */   
	SPI_SoftwareControlCSSConfig(SPIx,SPI_SoftwareControlCSS_Low);
  /* 发送指令，读取数据 */
  FLASH_SendByte(SPIx,W25X_ReadData);
  FLASH_SendByte(SPIx,(addr&0xFF0000)>>16);
  FLASH_SendByte(SPIx,(addr&0xFF00)>>8);
  FLASH_SendByte(SPIx,addr&0xFF);
	for(i=0;i<10;i++)
	{
  	data[i]=FLASH_SendByte(SPIx,Dummy_Byte);
	}
	printf("address: 0x%X\r\n",addr);
	for(i=0;i<10;i++)
	{
  	printf("read data%d:%X\r\n",i,data[i]);
		while(!UART_GetFlagStatus(UART0,UART_FLAG_TXE));
	}
  SPI_SoftwareControlCSSConfig(SPIx,SPI_SoftwareControlCSS_High);
}
void Flash_SectorErase(SPI_TypeDef* SPIx,u32 addr)
{
	//执行写使能
	SPI_FLASH_WriteEnable(SPI0);
  //进行扇区擦除
	SPI_SoftwareControlCSSConfig(SPIx,SPI_SoftwareControlCSS_Low);
  FLASH_SendByte(SPIx,W25X_SectorErase);
  FLASH_SendByte(SPIx,(addr&0xFF0000)>>16);
  FLASH_SendByte(SPIx,(addr&0xFF00)>>8);
  FLASH_SendByte(SPIx,addr&0xFF);
	SPI_SoftwareControlCSSConfig(SPIx,SPI_SoftwareControlCSS_High);
	SPI_FLASH_WaitForWriteEnd(SPI0);
}
void Flash_WriteByte(SPI_TypeDef* SPIx,u32 addr)
{
	u8 i,data[10]={0};
	//执行写使能
	SPI_FLASH_WriteEnable(SPI0);
	//进行数据写入
	SPI_SoftwareControlCSSConfig(SPIx,SPI_SoftwareControlCSS_Low);
  FLASH_SendByte(SPIx,W25X_PageProgram);
  FLASH_SendByte(SPIx,(addr&0xFF0000)>>16);
  FLASH_SendByte(SPIx,(addr&0xFF00)>>8);
  FLASH_SendByte(SPIx,addr&0xFF);
	for(i=0;i<10;i++)
	{
		data[i]=i;
	  FLASH_SendByte(SPIx,data[i]);	
	}
  SPI_SoftwareControlCSSConfig(SPIx,SPI_SoftwareControlCSS_High);
	SPI_FLASH_WaitForWriteEnd(SPI0);
}

void FLASH_ReadWrite(SPI_TypeDef* SPIx,u32 addr)
{
	Flash_SectorErase(SPI0,addr);
	Flash_ReadByte(SPI0,addr);
	Flash_WriteByte(SPI0,addr);
	Flash_ReadByte(SPI0,addr);
}

int main (void)
{
	uint32_t DeviceID;
	UART_GPIO_Config();
	UART_Mode_Config();
	printf("正在读取flash信息\r\n");
	SPI_GPIO_Config();
	FLASH_Init(SPI0);
	Software_Delay();
	DeviceID= FLASH_ReadID(SPI0);
	printf("Device ID:%X\r\n",DeviceID);
	FLASH_ReadWrite(SPI0,0x000);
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
