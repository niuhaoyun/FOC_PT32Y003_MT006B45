
/**
  ******************************************************************************
  * @file    Project:bldc driver
  * @author  应用开发团队
  * @version V1.0.0
  * @date    2021/12/28
  * @brief   Main 主函数
  *******************************************************************************/

/* Includes ------------------------------------------------------------------*/
#include "PT32Y003x.h"
#include "PT32xx_FocLib.h"
#include "PT_Bldc_AppConfig.h"

#ifdef MOTOPARAM_USED_INTER_FLASH
#include "PTBldc_HwConfig.h"
#include "motoBrd_RamMap.h"
#include "PT32Y003x_MotoBsp.h"
#include "PTMC_MotoParam.h"
#ifdef UART_USEAS_OSCROPE
#include "uart_Protocal.h"
#endif
/*************************************************************************************************/
/*************************************************************************************************/
/*************************************************************************************************/
#define		FLASH_ADDRESS_START			0x00003D00
#define		FLASH_ADDRESS_END				0x00003EFF
#define		FLASH_PAGE_BYTELENGTH		512
/*************************************************************************************************/
//固定一个数据页：512字节存储数据
/*************************************************************************************************/
uint16_t pkgLen;
uint16_t	mMotoBrd_LoadFlashParam(uint32_t * pTargetAddress,uint16_t opCtrl)
{
	uint16_t pkgSize;
	uint32_t wrAddr;
	uint32_t * srcAddr = pTargetAddress;
	PTMC_CONFIG_PKG * pPacketArray;
	if((pTargetAddress < (uint32_t *)0x20000000)||(pTargetAddress > (uint32_t *)0x200007FF))
		return 0;
	
	pPacketArray = (PTMC_CONFIG_PKG *)pTargetAddress;
	if(pPacketArray->PkgFlash_Ctrl != 0x89ABCDEF)	return 0;
	
	pkgLen = sizeof(PTMC_CONFIG_PKG);
	wrAddr = FLASH_ADDRESS_START;
	for(pkgSize = 0;pkgSize < pkgLen;pkgSize+=4)
	{
		if(opCtrl == 0x6789)
		{
			*pTargetAddress++ = IMMC_ReadWord(wrAddr);
			wrAddr += 4;
		}
	}
	pkgLen = pPacketArray->PkgFlash_Crc;
//	pPacketArray->PkgFlash_Ctrl = 0x11223344;
	pPacketArray->PkgFlash_Crc = 0;
	srcAddr += 4;
	pkgSize -= 18;
	pPacketArray->PkgFlash_Crc = crc16table((uint8_t *)srcAddr,pkgSize);
	if(pPacketArray->PkgFlash_Crc != pkgLen)
		pkgSize = 0;
	pPacketArray->PkgFlash_Ctrl = 0;
	return pkgSize;
}
/*************************************************************************************************/
/*************************************************************************************************/
/*************************************************************************************************/
bool	mMotoBrd_SaveFlashParam(uint32_t * pSourceAddress,uint16_t byteLen,uint16_t opCtrl)
{
	uint32_t wrAddr;
	PTMC_CONFIG_PKG * pPacketArray;
	if((pSourceAddress < (uint32_t *)0x20000000)||(pSourceAddress > (uint32_t *)0x200007FF))
		return false;
	pPacketArray = (PTMC_CONFIG_PKG *)pSourceAddress;
	if(pPacketArray->PkgFlash_Ctrl != 0x12345678)	return false;
	pkgLen = sizeof(PTMC_CONFIG_PKG);
	if(byteLen != pkgLen)		return false;
	if(byteLen <= FLASH_PAGE_BYTELENGTH)
	{
		pPacketArray->PkgFlash_Ctrl = 0x11223344;
		pPacketArray->PkgFlash_Crc = 0;
		pkgLen -= 18;
		pPacketArray->PkgFlash_Crc = crc16table((uint8_t *)(pSourceAddress + 4),pkgLen);
		wrAddr = FLASH_ADDRESS_START;
		for(pkgLen = 0;pkgLen < byteLen;pkgLen+=4)
		{
			if(opCtrl == 0xFEDC)
			{
				IMMC_WriteWord(wrAddr,*pSourceAddress++);
				wrAddr += 4;
			}
		}
		return true;
	}
	return false;
}
/*************************************************************************************************/
/*************************************************************************************************/
/*************************************************************************************************/
#endif
/*************************************************************************************************/
/*************************************************************************************************/
