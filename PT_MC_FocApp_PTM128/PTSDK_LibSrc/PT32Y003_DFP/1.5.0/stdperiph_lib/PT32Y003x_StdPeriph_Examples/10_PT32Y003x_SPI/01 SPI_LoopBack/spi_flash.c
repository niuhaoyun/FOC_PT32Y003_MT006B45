  /******************************************************************************
  * @file    PT32Y003x_spi.c
  * @author  应用开发团队
  * @version V1.0.0
  * @date    2023/4/25
  * @brief    This file provides extern flash functions
  *            
  ******************************************************************************
  * @attention
  *
  *
  *****************************************************************************/
  
/* Includes ------------------------------------------------------------------*/
#include "PT32Y003x_spi.h"
#include "spi_flash.h"
static uint16_t SPI_TIMEOUT_UserCallback(uint8_t errorCode);
static __IO uint32_t  SPITimeout = SPIT_LONG_TIMEOUT; 
/**
  * @brief  读取FLASH ID
  * @param 	无
  * @retval FLASH ID
  */
u32 SPI_FLASH_ReadID(SPI_TypeDef* SPIx)
{
  u32 Temp = 0, Temp0 = 0, Temp1 = 0, Temp2 = 0;

  /* 开始通讯：CS低电平 */   
  SPI_SoftwareControlCSSConfig(SPIx,SPI_SoftwareControlCSS_Low);

  /* 发送JEDEC指令，读取ID */
  SPI_FLASH_SendByte(SPIx,W25X_JedecDeviceID);

  /* 读取一个字节数据 */
  Temp0 = SPI_FLASH_SendByte(SPIx,Dummy_Byte);

  /* 读取一个字节数据 */
  Temp1 = SPI_FLASH_SendByte(SPIx,Dummy_Byte);

  /* 读取一个字节数据 */
  Temp2 = SPI_FLASH_SendByte(SPIx,Dummy_Byte);

 /* 停止通讯：CS高电平 */
  SPI_SoftwareControlCSSConfig(SPIx,SPI_SoftwareControlCSS_High);

  /*把数据组合起来，作为函数的返回值*/
	Temp = (Temp0 << 16) | (Temp1 << 8) | Temp2;

  return Temp;
}


 /**
  * @brief  向FLASH发送 写使能 命令
  * @param  none
  * @retval none
  */
void SPI_FLASH_WriteEnable(SPI_TypeDef* SPIx)
{
  /* 通讯开始：CS低 */
  SPI_SoftwareControlCSSConfig(SPIx,SPI_SoftwareControlCSS_Low);

  /* 发送写使能命令*/
  SPI_FLASH_SendByte(SPIx ,W25X_WriteEnable);

  /*通讯结束：CS高 */
  SPI_SoftwareControlCSSConfig(SPIx,SPI_SoftwareControlCSS_High);
}

/* WIP(busy)标志，FLASH内部正在写入 */
#define WIP_Flag                  0x01

 /**
  * @brief  等待WIP(BUSY)标志被置0，即等待到FLASH内部数据写入完毕
  * @param  none
  * @retval none
  */
void SPI_FLASH_WaitForWriteEnd(SPI_TypeDef* SPIx)
{
  uint8_t FLASH_Status = 0;

  /* 选择 FLASH: CS 低 */
  SPI_SoftwareControlCSSConfig(SPIx,SPI_SoftwareControlCSS_Low);

  /* 发送 读状态寄存器 命令 */
  SPI_FLASH_SendByte(SPIx ,W25X_ReadStatusReg);

  /* 若FLASH忙碌，则等待 */
  do
  {
		/* 读取FLASH芯片的状态寄存器 */
    FLASH_Status = SPI_FLASH_SendByte(SPIx ,Dummy_Byte);	 
  }
  while ((FLASH_Status & WIP_Flag) == SET);  /* 正在写入标志 */

  /* 停止信号  FLASH: CS 高 */
  SPI_SoftwareControlCSSConfig(SPIx,SPI_SoftwareControlCSS_High);
}

void SPI_FLASH_Init(SPI_TypeDef* SPIx)
{
  SPI_InitTypeDef  SPI_InitStructure;

  /* SPI 模式配置 */
  // FLASH芯片 支持SPI模式0及模式3，据此设置CPOL CPHA
 	SPI_InitStructure.SPI_MasterSlaveMode=SPI_MasterSlaveMode_Master;
	SPI_InitStructure.SPI_DataFrameFormat=SPI_DataFrameFormat_8b;
	SPI_InitStructure.SPI_ClockPolarity=SPI_ClockPolarity_Low;//空闲状态保持低电平
	SPI_InitStructure.SPI_ClockPhase=SPI_ClockPhase_1Edge;
	SPI_InitStructure.SPI_CSS=SPI_CSS_SoftwareControl;
	SPI_InitStructure.SPI_Prescaler=20;
	SPI_InitStructure.SPI_BaudRate=20;
  SPI_Init(SPIx , &SPI_InitStructure);

  /* 使能 SPI  */
  SPI_Cmd(SPIx , ENABLE);	
}




 /**
  * @brief  使用SPI发送一个字节的数据
  * @param  byte：要发送的数据
  * @retval 返回接收到的数据
  */
uint8_t SPI_FLASH_SendByte(SPI_TypeDef* SPIx,uint8_t byte)
{
	 SPITimeout = SPIT_FLAG_TIMEOUT;
  /* 等待发送缓冲区为空，TXE事件 */
  while (SPI_GetFlagStatus(SPIx , SPI_FLAG_TNF) == RESET)
	{
    if((SPITimeout--) == 0) return SPI_TIMEOUT_UserCallback(0);
   }

  /* 写入数据寄存器，把要写入的数据写入发送缓冲区 */
  SPI_SendData(SPIx , byte);

	SPITimeout = SPIT_FLAG_TIMEOUT;
  /* 等待接收缓冲区非空，RXNE事件 */
  while (SPI_GetFlagStatus(SPIx , SPI_FLAG_RXNE) == RESET)
  {
    if((SPITimeout--) == 0) return SPI_TIMEOUT_UserCallback(1);
   }

  /* 读取数据寄存器，获取接收缓冲区数据 */
  return SPI_ReceiveData(SPIx );
}





/**
  * @brief  等待超时回调函数
  * @param  None.
  * @retval None.
  */
static  uint16_t SPI_TIMEOUT_UserCallback(uint8_t errorCode)
{
  /* 等待超时后的处理,输出错误信息 */
  FLASH_ERROR("SPI 等待超时!errorCode = %d",errorCode);
  return 0;
}

