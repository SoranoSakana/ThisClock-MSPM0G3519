#include "flash.h"
// 全局命令状态，在 flash.h 中以 extern 声明
volatile DL_FLASHCTL_COMMAND_STATUS gCmdStatus;

uint8_t gWriteBuffer[256] = {0};
uint8_t gReadBuffer[256] = {0};
volatile bool Flash_Valid = false;
bool enable_flash = false;
bool gFlashWriteReq = false;

// 清除指定地址的FLASH数据
void Flash_Clear(uint32_t address)
{
    if (!enable_flash) return;
    DL_FlashCTL_unprotectSector(FLASHCTL, address, DL_FLASHCTL_REGION_SELECT_MAIN);
    gCmdStatus = DL_FlashCTL_eraseMemoryFromRAM(FLASHCTL, address, DL_FLASHCTL_COMMAND_SIZE_SECTOR);
    Flash_Valid = false;
}

// 从指定地址读取8位FLASH数据
uint8_t Flash_ReadByte(uint32_t address)
{
    return *(uint8_t *)address;
}

// 向写入缓冲区写入8位FLASH数据
void Flash_WriteByteToBuffer(uint8_t gWriteBuffer_Offset, uint8_t data)
{
    gWriteBuffer[gWriteBuffer_Offset] = data;
}

// 从指定地址读取指定长度（字节数）FLASH数据到读取缓冲区
void Flash_Read(uint32_t address, uint8_t *read_buffer, uint8_t byte_count)
{
    for (uint8_t idx = 0; idx < byte_count; idx++)
        read_buffer[idx] = Flash_ReadByte(address + idx * 8);
}

// 从写入缓冲区写入全部FLASH数据到指定地址
void Flash_Write(uint32_t address, uint8_t *write_buffer, uint8_t byte_count)
{
    // 解除扇区保护
    DL_FlashCTL_unprotectSector(FLASHCTL, address, DL_FLASHCTL_REGION_SELECT_MAIN);
    // 擦除扇区
    gCmdStatus = DL_FlashCTL_eraseMemoryFromRAM(FLASHCTL, address, DL_FLASHCTL_COMMAND_SIZE_SECTOR);
    // 标记FLASH无效
    Flash_Valid = false;
    // 解除扇区保护
    DL_FlashCTL_unprotectSector(FLASHCTL, address, DL_FLASHCTL_REGION_SELECT_MAIN);
    // 写入数据
    for (int idx = 0; idx < byte_count; idx++)
    {
        // 解除扇区保护
        DL_FlashCTL_unprotectSector(FLASHCTL, address + idx * 8, DL_FLASHCTL_REGION_SELECT_MAIN);
        // 写入数据
        DL_FlashCTL_programMemoryFromRAM8WithECCGenerated(
            FLASHCTL, address + idx * 8, (uint8_t *)&(write_buffer[idx]));
        Flash_Valid = true;
    }
    LED_Toggle(7);
}