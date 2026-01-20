#ifndef __FLASH_H__
#define __FLASH_H__

#include "ti_msp_dl_config.h"
#include "bsp.h"

#define MAIN_BASE_ADDRESS (0x00010000)
extern volatile DL_FLASHCTL_COMMAND_STATUS gCmdStatus;
extern bool enable_flash;
extern volatile bool Flash_Valid;
extern uint8_t gWriteBuffer[256];
extern uint8_t gReadBuffer[256];
extern bool gFlashWriteReq;

// 清除指定地址的FLASH数据
void Flash_Clear(uint32_t address);

// 从指定地址读取8位FLASH数据
uint8_t Flash_ReadByte(uint32_t address);

// 从指定地址读取指定长度（字节数）FLASH数据到读取缓冲区
void Flash_Read(uint32_t address, uint8_t* read_buffer, uint8_t byte_count);

// 向写入缓冲区写入8位FLASH数据
void Flash_WriteByteToBuffer(uint8_t gWriteBuffer_Offset, uint8_t data);

// 从写入缓冲区写入指定长度（字节数）的FLASH数据到指定地址
void Flash_Write(uint32_t address, uint8_t* write_buffer, uint8_t byte_count);

#endif