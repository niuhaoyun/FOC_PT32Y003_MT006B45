/******************************************************************************
  * @Example IMMC
  * @author  应用开发团队
  * @version V1.5.0
  * @date    2023/9/1
  * @brief   通过Pai-Write上位机传输bin/hex文件,并利用IAP进行bootloader升级APP
  *          
  ******************************************************************************
  * @attention	串口特性为：波特率19200，1位停止位，无奇偶校验
  *	使用该例程需注意：
	*							 1.首先确保PA3引脚与VDD短接
	*							 2.将程序烧录至PT32Y003x
	*							 3.打开Pai-Write上位机，通过拓展小工具窗口连接串口
	*							 4.连接成功后，按下Demo板载RESET_KEY按钮,Pai-Write上位机出现“已和目标机芯片握手成功，请发送文件”字样
	*							 5.选择工程目录下的bin文件或时hex文件（PT32Y003x.bin/PT32Y003x.hex），并点击传输，等待传输完成，Pai-Write上位机出现“发送完成”字样
	*							 6.此时断开Pai-Write上位机串口，并打开其他串口上位机，并连接串口
	*							 7.将PA3与VDD断开，将PA3连接至GND
	*							 8.此时串口上位机显示“IAP APP1 at 0x2000 START”字样，证明升级APP成功
	*							 9.若需要烧录其他例程，请先将PA3引脚与VDD短接后，重新上电即可
  *
  * 当前的固件仅供指导, 目的是向客户提供有关其产品的编码信息,以节省他们的时间。
  * 对于因此类固件的内容/或客户使用其中包含的编码信息而引起的任何索赔, * Pai-IC 不对任何直接， 间接或继发的损害负责。
  *
  * (C) 版权所有 Pai-IC Microelectronics
  *
  *****************************************************************************/
	
#include "PT32Y003x.h"
#include "string.h"

#define PACKET_SEQNO_INDEX      (1)
#define PACKET_SEQNO_COMP_INDEX (2)

#define PACKET_HEADER           (3)
#define PACKET_TRAILER          (2)
#define PACKET_OVERHEAD         (PACKET_HEADER + PACKET_TRAILER)
#define PACKET_SIZE             (128)
#define PACKET_1K_SIZE          (1024)

#define FILE_NAME_LENGTH        (256)
#define FILE_SIZE_LENGTH        (16)

#define SOH                     (0x01)  //128字节数据包开始
#define STX                     (0x02)  //1024字节的数据包开始
#define EOT                     (0x04)  //结束传输
#define ACK                     (0x06)  //回应
#define NAK                     (0x15)  //没回应
#define CA                      (0x18)  //这两个相继中止转移
#define CRC16                   (0x43)  //'C' == 0x43, 需要 16-bit CRC 

#define ABORT1                  (0x41)  //'A' == 0x41, 用户终止 
#define ABORT2                  (0x61)  //'a' == 0x61, 用户终止

#define NAK_TIMEOUT             (0x40000)
#define MAX_ERRORS              (5)

#define CMD_STRING_SIZE       	128
#define BootAddress           	0x800
#define ApplicationAddress    	0x2000	//8k开始
#define PAGE_SIZE             	0x200   //512 byte
#define FLASH_SIZE          	0x10000  	//64 KBytes

#define ww(addr, value)     (*((uint32_t volatile *) (addr)) = value)
#define rw(addr)            (*((uint32_t volatile *) (addr)))
u32 Detect_counter = 0;//Systick监测计数
uint8_t UART_Buffer[1024] = {0};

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
	UART_InitStruct.UART_BaudRate = 19200;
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
* @brief GPIO驱动函数
* @param 无
* @retval 无
*/
void GPIO_Driver(void)
{
	GPIO_InitTypeDef GPIO_InitStruct;
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_In;
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_3;
	GPIO_InitStruct.GPIO_Pull = GPIO_Pull_Up;
	GPIO_Init(GPIOA,&GPIO_InitStruct);
}

/**
* @brief Systick驱动函数
* @param 无
* @retval 无
*/
void Systick_Driver(void)
{
	uint32_t SYSCLK=0;
	SYSCLK = RCC_GetClockFreq(RCC_SYSCLK);//获得系统时钟
	SysTick_Config(SYSCLK/200);//0.2ms计数一次
}

/**
* @brief 串口字符串发送函数
* @param data:发送字符串
* @retval 无
*/
void UART_SendString(u8 *data)
{
	while (*data != '\0')//只要字符不是'\0'就继续发。
	{
		UART_SendData(UART0,*data);
		while(UART_GetFlagStatus(UART0,UART_FLAG_TXO)!=SET);
		data++;
	}
}

/**
* @brief 串口单字节发送函数
* @param data:发送字符串
* @retval 无
*/
void UART_SendByte(u8 data)
{
	UART_SendData(UART0,data);
	while(UART_GetFlagStatus(UART0,UART_FLAG_TXO)!=SET);
}

/**
* @brief 等待串口数据
* @param data:接受数据
* @retval 等待数据结果
*/
u8 UART_WaitForData(u8 *data)
{
	if(UART_GetFlagStatus(UART0,UART_FLAG_RXNE)!=RESET)//接收缓冲队列非空
	{
		*data = UART_ReceiveData(UART0);//读到的数据，并返回
		return 1;
	}
	else
	{
		return 0;
	}
}

/**
* @brief 获取PC上位机串口数据
* @param 无
* @retval 所获取数据
*/
u8 UART_GetPCData(void)
{
	u8 data = 0;
	while(Detect_counter<5000)
	{
		if(UART_WaitForData((u8*)&data))break;
	}
	return data;
}

/**
* @brief 接受串口单字节函数
* @param 接受数据/超时时间
* @retval 超时与否(0/-1)
*/
static  int32_t Receive_Byte (u8 *c,u32 timeout)
{
	while (timeout-- > 0)
	{
		if (UART_WaitForData(c) == 1)//接收一个字节。
		{
				return 0;
		}
	}
	return -1;
}

/**
* @brief 接受串口传输包
* @param 接受数据/数据长度/超时时间
* @retval 是否成功接受(0/-1)
*/
static int32_t Receive_Packet (u8 *data, s32 *length, u32 timeout)
{
    uint16_t i, packet_size;
    uint8_t c;
    *length = 0;
    if (Receive_Byte(&c, timeout) != 0)//接收一个字节，==0代表成功。
    {
        return -1;
    }
    switch (c)
    {
    case SOH:
        packet_size = PACKET_SIZE;//128
        break;
    case STX:
        packet_size = PACKET_1K_SIZE;//1024
        break;
    case EOT:				//传输结束
        return 0;
    case CA:				//传输终止。
        if ((Receive_Byte(&c, timeout) == 0) && (c == CA))//连续两个CA.表示传输终止。
        {
            *length = -1;
            return 0;
        }
        else
        {
            return -1;
        }
    case ABORT1:
    case ABORT2:
        return 1;		//这两个是用户终止。
    default:
        return -1;
    }
    *data = c;
    for (i = 1; i < (packet_size + PACKET_OVERHEAD); i ++)//加上头部和尾部长度，是整个帧的大小。PACKET_OVERHEAD==5
    {
        if (Receive_Byte(data + i, timeout) != 0)	//把读取的字节存入data中。
        {
            return -1;
        }
    }
    if (data[PACKET_SEQNO_INDEX] != ((data[PACKET_SEQNO_COMP_INDEX] ^ 0xff) & 0xff))//dara[1]和data[2]互为反码。否则错误。
    {
        return -1;
    }
    *length = packet_size;
    return 0;
}

u8 file_name[FILE_NAME_LENGTH];
//用户程序Flash偏移
u32 FlashDestination = ApplicationAddress;
u32 RamSource;

/**
* @brief Ymodem传输协议
* @param 接受数据
* @retval 是否成功接受(0/-1)
*/
int32_t UART_YmodemReceiveAndDownload(u8 *buf)
{
		u8 packet_data[PACKET_1K_SIZE + PACKET_OVERHEAD], file_size[FILE_SIZE_LENGTH], *file_ptr, *buf_ptr;
    s32 i, j, packet_length, session_done, file_done, packets_received, errors, session_begin, size = 0;
		u8 eot_count = 0;
    //初始化Flash地址变量
    FlashDestination = ApplicationAddress;	//ApplicationAddress==0X8000,BOOTLOADER的flash区域。
																						//当盘古bootloader运行运行时，写入0x8000 ~ 0xF5FF，实际是往Flash的0x0000~ 0x75FF
    for (session_done = 0, errors = 0, session_begin = 0; ;)
    {
        for (packets_received = 0, file_done = 0, buf_ptr = buf; ;)
        {
            switch (Receive_Packet(packet_data, &packet_length, NAK_TIMEOUT))//NAK_TIMEOUT==0x100000
            {	
						//0: 正常返回;  -1: 超时或者数据包错误
            case 0:		//正常																										
                errors = 0;
                switch (packet_length)
                {
                    //发送端终止
                case - 1:
                    UART_SendByte(ACK);
                    return 0;
                    //结束传输
                case 0://接收到EOT时是这句。
                    UART_SendByte(ACK);
								if(eot_count==1)
										UART_SendByte(CRC16);
										eot_count++;
                    file_done = 1;
                    break;
                    //正常的数据包，数据长度大于零的。
                default:
										if((packet_data[PACKET_SEQNO_INDEX] & 0xff) != (packets_received & 0xff))//packet_data[1]接收的帧数对不上会发送NAK
                    {
											if(packet_data[1]==0)
											{
											  UART_SendByte(ACK);
                        file_done = 1;
                        session_done = 1;
                        break;//退出switch (packet_length)，直接到if(file_done!=0)这句
											}
                    }
                    else
                    {
                        if (packets_received == 0)//第0帧。主要包含文件名。数据大小。
                        {
                            //文件名数据包
                            if (packet_data[PACKET_HEADER] != 0)//不等于零代表是带文件名的帧。
                            {
                                //文件名数据包有效数据区域
                                for (i = 0, file_ptr = packet_data + PACKET_HEADER; (*file_ptr != 0) && (i < FILE_NAME_LENGTH);)
                                {
                                    file_name[i++] = *file_ptr++;
                                }
                                file_name[i++] = '\0';
                                for (i = 0, file_ptr ++; (*file_ptr != ' ') && (i < FILE_SIZE_LENGTH);)
                                {
                                    file_size[i++] = *file_ptr++;
                                }
                                file_size[i++] = '\0';
																size=0;
																for(i=0;file_size[i] != '\0';i++)
																{
																	size*=10;
																	size+=file_size[i]-'0';	
																}
                                //测试数据包是否过大
                                if (size > (FLASH_SIZE - 1))	//FLASH_SIZE=32K
                                {
                                    //结束
                                    UART_SendByte(CA);
                                    UART_SendByte(CA);
                                    return -1;
                                }
                                UART_SendByte(ACK);
                                UART_SendByte(CRC16);//文件名和大小的帧传输结束，发送一个ack和c
                            }
                            //文件名数据包空，结束传输
                            else
                            {
																//这个代表最后一帧数据都是零的。SOH 00 FF 0 0000......
                                UART_SendByte(ACK);
                                file_done = 1;
                                session_done = 1;
                                break;//退出switch (packet_length)，直接到if(file_done!=0)这句。
                            }
                        }
                        //数据包
                        else	//第0帧以外，1,2,3等等。
                        {
                            memcpy(buf_ptr, packet_data + PACKET_HEADER, packet_length);//packet_length=128或者1024，最后两个是crc，不用写入。
                            RamSource = (uint32_t)buf;
                            for (j = 0; (j < packet_length) && (FlashDestination <  ApplicationAddress + size); j += 4)	//SIZE是指文件大小
                            {
																	//把接收到的数据编写到Flash中
															    IMMC->AR  = FlashDestination;//要写入的地址。
		                              IMMC->DR  = *(uint32_t*)RamSource;//要写入的数据，4字节写入
															    IMMC->CR = 0xADEB0121;//FLCMD,对应MAIN CODE区域的安全密码为0xADEB，写模式，一个等待周期，启动操作。
																	FlashDestination += 4;
																	RamSource += 4;
                            }
                            UART_SendByte(ACK);//接收完发送ACK.
                        }
                        packets_received ++;//	包计数。
                        session_begin = 1;
                    }
                }
                break;
            case 1:	//用户终止。下面的default和这个对应switch (Receive_Packet(packet_data, &packet_length, NAK_TIMEOUT))
								UART_SendByte(CA);//发送两个CA，表示传输终止。
                UART_SendByte(CA);
                return -3;
            default://超时的话，在这里
                if (session_begin > 0)
                {
                    errors ++;
                }
                if (errors > MAX_ERRORS)
                {
                    UART_SendByte(CA);
                    UART_SendByte(CA);
                    return 0;
                }
                UART_SendByte(CRC16);	//发送字符“c”，表示请求数据。
                break;
            }
            if (file_done != 0)
            {
                break;
            }
        }
        if (session_done != 0)//文件名为空，导致整个传输结束。
        {
            break;								
        }
    }
		UART_SendByte(8);
    return (int32_t)size;
}

/**
* @brief 串口获取新APP
* @param 无
* @retval 无
*/
void User_GetNewAPP(void)
{
	u8 PC_data = 0;
	static u8 WithPC_status = 0;
	while(Detect_counter<300)
	{
		switch(WithPC_status)
		{
			case 0:
				UART_SendString("5A5A5A6A\r\n");//发送至上位机
				WithPC_status = 1;//与PC连接状态标志位置1
				break;
			case 1:
				PC_data = UART_GetPCData();//6秒内没接收到数据将跳出
				if(PC_data == 0x31)//数字1的ascii码0X31
				{
					UART_SendByte(CRC16);//当接收到0x31的时候，就先发送一个C，以免上位机等待太久
					UART_YmodemReceiveAndDownload(&UART_Buffer[0]);//接受上位机传输文件并且写入
				}
				break;
		  default:
				break;
		}
	}
}

int main (void)
{
	if(IMMC->BSR == IMMC_BSR_IAPF){}//判断是否使能IAP
	else
	{
		ww(0x4000000C, 0x4238);//MTP地址寄存器操作
		ww(0x40000010, 0xD30000);//使能IAP
		ww(0x40000000, 0xC5AE0121);//MTP命令寄存器 开始写
		RCC_AdvancedSoftwareReset(RCC_AdvancedSoftwareReset_CWR);//产生配置字复位
	}
	GPIO_Driver();//PA3配置
	UART_Driver();//UART0配置
	Systick_Driver();//通过Systick监测超时
	User_GetNewAPP();//通过串口获取用户新APP更新
	while(1)
	{
		if(GPIO_ReadDataBit(GPIOA,GPIO_Pin_3)!=SET)//当IO获取为低电平
		{
			IMMC->IAPAR = 0x2000;//设置APP地址
			RCC_AdvancedSoftwareReset(RCC_AdvancedSoftwareReset_CPU);//产生CPU复位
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
	printf("Wrong parameters value: file %s on line %ld\r\n", file, line);
	/* Infinite loop */
	while (1)
	{
	}
}
#endif
