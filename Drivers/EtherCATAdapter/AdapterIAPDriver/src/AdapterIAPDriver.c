/******************************************************************
*版权所有 (C)2012, 南京埃润技术技术有限公司
*
*文件名称:  AdapterIAPDriver.c
*文件标识:
*内容摘要:
*其它说明:
*当前版本:
*作    者: 杨文凡 we014
*完成日期:  2013/9/3
*
*修改记录1:
*    修改日期:
*    版 本 号:
*    修 改 人:
*    修改内容:
******************************************************************/

/******************************************************************
*                             头文件                              *
******************************************************************/
#include "AdapterIAPDriver.h"
/******************************************************************
*                            常量                                 *
******************************************************************/

/******************************************************************
*                           宏定义                                *
******************************************************************/

/******************************************************************
*                           数据类型                              *
******************************************************************/

/******************************************************************
*                         全局变量定义                            *
******************************************************************/
IAP_uint8_t gucIAPBuffer[IAP_BUFFER_SIZE]@0x20000000;  
IAP_uint32_t uiIAPWatchdogCount@0x20000200;

/******************************************************************
*                          局部函数声明                            *
******************************************************************/
static void IAP_FLASH_Unlock(void);
static IAP_FLASH_Status IAP_FLASH_EraseSector(IAP_uint32_t FLASH_Sector);
static IAP_FLASH_Status IAP_FLASH_ProgramWord(IAP_uint32_t Address, IAP_uint32_t Data);
static IAP_FLASH_Status IAP_FLASH_WaitForLastOperation(void);
static IAP_FLASH_Status IAP_FLASH_GetStatus(void);
static IAP_uint8_t EtherCATAdapterUpgradeRead (IAP_uint32_t uiReadAddr, 
                                    IAP_uint8_t *pucBufferRead, IAP_uint16_t usReadLength);
static IAP_uint8_t EtherCATAdapterUpgradeWrite(IAP_uint32_t uiWriterAddr, 
                               IAP_uint8_t *pucBufferWrite, IAP_uint16_t usWriteLength);
static void EtherCATIAPFeedWatchDog(void);

/******************************************************************
*                         全局函数实现                            *
******************************************************************/

/******************************************************************
*                         局部函数实现                            *
******************************************************************/
/******************************************************************
*函数名称:IAP_FLASH_Unlock
*功能描述:解锁Flash空间
*输入参数:无
*输出参数:无
*返回值:无
*其它说明:
*修改日期    版本号   修改人    修改内容
*---------------------------------------------------
*2013/9/3                              杨文凡 we014
******************************************************************/
static void IAP_FLASH_Unlock(void)
{
  if((IAP_FLASH->CR & IAP_FLASH_CR_LOCK) != 0)
  {
    /* Authorize the FLASH Registers access */
    IAP_FLASH->KEYR = IAP_FLASH_KEY1;
    IAP_FLASH->KEYR = IAP_FLASH_KEY2;
  }  
}
/******************************************************************
*函数名称:IAP_FLASH_EraseSector
*功能描述:擦除Flash扇区
*输入参数:FLASH_Sector   擦除的扇区号
*输出参数:无
*返回值:
*其它说明:
*修改日期    版本号   修改人    修改内容
*---------------------------------------------------
*2013/9/3                              杨文凡 we014
******************************************************************/
static IAP_FLASH_Status IAP_FLASH_EraseSector(IAP_uint32_t FLASH_Sector)
{
  IAP_uint32_t tmp_psize = 0x0;
  IAP_FLASH_Status status = IAP_FLASH_COMPLETE;

  tmp_psize = IAP_FLASH_PSIZE_WORD;
  IAP_FLASH->SR |= 0xC0;

  /* Wait for last operation to be completed */
  status = IAP_FLASH_WaitForLastOperation();
  if(status == IAP_FLASH_COMPLETE)
  { 
    /* if the previous operation is completed, proceed to erase the sector */
    IAP_FLASH->CR &= IAP_CR_PSIZE_MASK;
    IAP_FLASH->CR |= tmp_psize;
    IAP_FLASH->CR &= IAP_SECTOR_MASK;
    IAP_FLASH->CR |= IAP_FLASH_CR_SER | FLASH_Sector;
    IAP_FLASH->CR |= IAP_FLASH_CR_STRT;
    
    /* Wait for last operation to be completed */
    status = IAP_FLASH_WaitForLastOperation();
    
    /* if the erase operation is completed, disable the SER Bit */
    IAP_FLASH->CR &= (~IAP_FLASH_CR_SER);
    IAP_FLASH->CR &= IAP_SECTOR_MASK; 
  }
  /* Return the Erase Status */
  return status;
}

/******************************************************************
*函数名称:IAP_FLASH_ProgramWord
*功能描述:Flash空间编程函数
*输入参数:Address    写入地址
                         Data        写入数据
*输出参数:无
*返回值:
*其它说明:
*修改日期    版本号   修改人    修改内容
*---------------------------------------------------
*2013/9/3                              杨文凡 we014
******************************************************************/
static IAP_FLASH_Status IAP_FLASH_ProgramWord(IAP_uint32_t Address, IAP_uint32_t Data)
{
  IAP_FLASH_Status status = IAP_FLASH_COMPLETE;

  /* Wait for last operation to be completed */
  status = IAP_FLASH_WaitForLastOperation();
  
  if(status == IAP_FLASH_COMPLETE)
  {
    /* if the previous operation is completed, proceed to program the new data */
    IAP_FLASH->CR &= IAP_CR_PSIZE_MASK;
    IAP_FLASH->CR |= IAP_FLASH_PSIZE_WORD;
    IAP_FLASH->CR |= IAP_FLASH_CR_PG;
  
    *(IAP__IO IAP_uint32_t*)Address = Data;
        
    /* Wait for last operation to be completed */
    status = IAP_FLASH_WaitForLastOperation();

    /* if the program operation is completed, disable the PG Bit */
    IAP_FLASH->CR &= (~IAP_FLASH_CR_PG);
  } 
  /* Return the Program Status */
  return status;
}

/******************************************************************
*函数名称:IAP_FLASH_WaitForLastOperation
*功能描述:判断Flash空间是否写完成
*输入参数:无
*输出参数:无
*返回值:
*其它说明:
*修改日期    版本号   修改人    修改内容
*---------------------------------------------------
*2013/9/3                              杨文凡 we014
******************************************************************/
static IAP_FLASH_Status IAP_FLASH_WaitForLastOperation(void)
{ 
  IAP__IO IAP_FLASH_Status status = IAP_FLASH_COMPLETE;
   
  /* Check for the FLASH Status */
  status = IAP_FLASH_GetStatus();

  /* Wait for the FLASH operation to complete by polling on BUSY flag to be reset.
     Even if the FLASH operation fails, the BUSY flag will be reset and an error
     flag will be set */
  while(status == IAP_FLASH_BUSY)
  {
    status = IAP_FLASH_GetStatus();
  }
  /* Return the operation status */
  return status;
}

/******************************************************************
*函数名称:IAP_FLASH_GetStatus
*功能描述:获取Flash操作状态
*输入参数:无
*输出参数:无
*返回值:
*其它说明:
*修改日期    版本号   修改人    修改内容
*---------------------------------------------------
*2013/9/3                              杨文凡 we014
******************************************************************/
static IAP_FLASH_Status IAP_FLASH_GetStatus(void)
{
  IAP_FLASH_Status flashstatus = IAP_FLASH_COMPLETE;
  
  if((IAP_FLASH->SR & IAP_FLASH_FLAG_BSY) == IAP_FLASH_FLAG_BSY) 
  {
    flashstatus = IAP_FLASH_BUSY;
  }
  else 
  {  
    if((IAP_FLASH->SR & IAP_FLASH_FLAG_WRPERR) != (IAP_uint32_t)0x00)
    { 
      flashstatus = IAP_FLASH_ERROR_WRP;
    }
    else 
    {
      if((IAP_FLASH->SR & (IAP_uint32_t)0xEF) != (IAP_uint32_t)0x00)
      {
        flashstatus = IAP_FLASH_ERROR_PROGRAM; 
      }
      else
      {
        if((IAP_FLASH->SR & IAP_FLASH_FLAG_OPERR) != (IAP_uint32_t)0x00)
        {
          flashstatus = IAP_FLASH_ERROR_OPERATION;
        }
        else
        {
          flashstatus = IAP_FLASH_COMPLETE;
        }
      }
    }
  }
  /* Return the FLASH Status */
  return flashstatus;
}

/******************************************************************
*函数名称:EtherCATAdapterUpgradeRead
*功能描述:从代码备份区读取数据
*输入参数:uiReadAddr     读取操作首地址
                        pucBufferRead   读取缓存
                        usReadLength   读取数据长度
*输出参数:无
*返回值:1           失败
                   0           成功
*其它说明:
*修改日期    版本号   修改人    修改内容
*---------------------------------------------------
*2013/9/3                              杨文凡 we014
******************************************************************/
static IAP_uint8_t EtherCATAdapterUpgradeRead (IAP_uint32_t uiReadAddr, 
                                    IAP_uint8_t *pucBufferRead, IAP_uint16_t usReadLength)
{
    IAP_uint16_t i = 0;
    IAP_uint32_t *puiBufferRead = NULL;
    IAP_uint32_t uiCount = 0;
    
    /*判断读操作是否在可读取区域*/
    if (uiReadAddr < IAP_FLASH_CODE_BACKUP_AREA_START)
    {
        return 1;
    }
    /*判读读取缓存是否为空*/
    if (NULL == pucBufferRead)
    {
        return 1;
    }
    /*判断读取操作长度是否等于256*/
    if (IAP_BUFFER_SIZE != usReadLength)
    {
        return 1;
    }

    puiBufferRead = (IAP_uint32_t *)pucBufferRead;
    uiCount = (usReadLength/IAP_COPY_LENGTH);    
    for (i=0; i < uiCount; i++)
    {
        *puiBufferRead = *((IAP_uint32_t *)uiReadAddr);
        puiBufferRead = puiBufferRead + IAP_ADDRESS_OFFSET_ONE;        
        uiReadAddr = uiReadAddr + IAP_COPY_LENGTH;
    }

    return 0;
}

/******************************************************************
*函数名称:EtherCATAdapterUpgradeWrite
*功能描述:对运行代码区进行升级操作
*输入参数:uiWriterAddr     写入操作首地址
*输出参数:pucBufferWrite   写入数据缓存
                        usWriteLength    写入数据长度
*返回值:  1         失败
                     0         成功
*其它说明:
*修改日期    版本号   修改人    修改内容
*---------------------------------------------------
*2013/9/3                              杨文凡 we014
******************************************************************/
static IAP_uint8_t EtherCATAdapterUpgradeWrite(IAP_uint32_t uiWriterAddr, 
                               IAP_uint8_t *pucBufferWrite, IAP_uint16_t usWriteLength)
{
    IAP_uint8_t i = 0;
    IAP_uint32_t *puiWriteData = NULL;
    
    /*判断写入缓存是否为空*/
    if (NULL == pucBufferWrite)
    {
        return 1;
    }
    /*判断写入数据长度是否为256*/
    if (IAP_BUFFER_SIZE != usWriteLength)
    {
        return 1;
    }

    puiWriteData = (IAP_uint32_t *)pucBufferWrite;

    for (i = 0; i < IAP_PACKAGE_WRITE_COUNT; i++)
    {
    
        IAP_FLASH->SR |= 0xC0;
        /*拷贝4字节数据*/
        if(IAP_FLASH_COMPLETE != IAP_FLASH_ProgramWord(uiWriterAddr, *puiWriteData))
        {
            return 1;
        }

        /*地址偏移*/
        uiWriterAddr = uiWriterAddr + IAP_COPY_LENGTH;
        puiWriteData = puiWriteData + IAP_ADDRESS_OFFSET_ONE;
    }

    return 0;
}

/******************************************************************
*函数名称:EtherCATIAPFeedWatchDog
*功能描述:在IAP升级时进行喂狗
*输入参数:
*输出参数:
*返回值:
*其它说明:
*修改日期    版本号   修改人    修改内容
*---------------------------------------------------
*2013/9/5                              杨文凡 we014
******************************************************************/
static void EtherCATIAPFeedWatchDog(void)
{
    if (0 == uiIAPWatchdogCount)
    {
        IAP_GPIOC->BSRRH = IAP_GPIO_Pin_0;
        uiIAPWatchdogCount = 1;
    }
    else
    {
        IAP_GPIOC->BSRRL = IAP_GPIO_Pin_0;
        uiIAPWatchdogCount = 0;
    }

}

/******************************************************************
*函数名称:STF2CortexMIapUpgrade
*功能描述:从代码备份区拷贝代码，
                        对代码1区实现升级操作
*输入参数:无
*输出参数:无
*返回值:无
*其它说明:
*修改日期    版本号   修改人    修改内容
*---------------------------------------------------
*2013/9/3                              杨文凡 we014
******************************************************************/
__root static void EtherCATAdapterUpgrade (void) @".EtherCATAdapterUpgrade"
{
    IAP_uint16_t usbufferlength = 0;
    IAP_uint16_t usUpgradePackageCount = 0;
    IAP_uint32_t uiWriteAddress = 0;
    IAP_uint32_t uiReadAddress = 0;
    IAP_uint8_t *pucIAPbuffer = NULL;
    IAP_FLASH_Status eStatus = IAP_FLASH_COMPLETE;

    /*关中断*/
    asm ("CPSID   I");
    /*解锁Flash*/
    IAP_FLASH_Unlock();

    /*每包长度为256字节*/
    usbufferlength = IAP_BUFFER_SIZE;
    pucIAPbuffer = gucIAPBuffer;

    /*擦除运行代码区:扇区0，扇区4和扇区5*/
    eStatus = IAP_FLASH_EraseSector(IAP_FLASH_Sector_0);
    if (IAP_FLASH_COMPLETE != eStatus)
    {
        return;
    }
    eStatus = IAP_FLASH_EraseSector(IAP_FLASH_Sector_4);
    if (IAP_FLASH_COMPLETE != eStatus)
    {
        return;
    }
    
    eStatus = IAP_FLASH_EraseSector(IAP_FLASH_Sector_5);
    if (IAP_FLASH_COMPLETE != eStatus)
    {
        return;
    }

    /*读取地址开始地址*/
    uiReadAddress = IAP_FLASH_CODE_BACKUP_AREA_START;
    /*从代码备份读取代码，拷贝到扇区0*/
    for (usUpgradePackageCount=0; usUpgradePackageCount<IAP_CODE_AREA_1_MAX_WRITE_PACKAGE_COUNT; usUpgradePackageCount++)
    {
        /*看门狗喂狗*/
           EtherCATIAPFeedWatchDog();

        /*写入首地址*/
        uiWriteAddress = IAP_FLASH_CODE_AREA_1_START + usUpgradePackageCount * usbufferlength;

        /*从代码备份区读取更新包*/
        if (0 != EtherCATAdapterUpgradeRead(uiReadAddress, pucIAPbuffer, usbufferlength))
        {
            return;
        }
        
        /*写入代码区*/
        if (0 != EtherCATAdapterUpgradeWrite(uiWriteAddress, pucIAPbuffer, usbufferlength))
        {
            return;
        }
        
        /*更新读取地址*/
        uiReadAddress = uiReadAddress + usbufferlength;
    }
    /*从代码备份区读取代码，拷贝到扇区4和扇区5*/
    for (usUpgradePackageCount=0; usUpgradePackageCount<IAP_CODE_AREA_2_MAX_WRITE_PACKAGE_COUNT; usUpgradePackageCount++)
    {
        /*看门狗喂狗*/
        EtherCATIAPFeedWatchDog();

        /*更新写入首地址*/
        uiWriteAddress = IAP_FLASH_CODE_AREA_2_START + usUpgradePackageCount * usbufferlength;

        /*从代码备份区读取更新包*/
        if (0 != EtherCATAdapterUpgradeRead(uiReadAddress, pucIAPbuffer, usbufferlength))
        {
            return;
        }
        
        /*写入代码区*/
        if(0 != EtherCATAdapterUpgradeWrite(uiWriteAddress, pucIAPbuffer, usbufferlength))
        {
            return;
        }

        /*更新读取地址*/
        uiReadAddress = uiReadAddress + usbufferlength;
    }

    /*擦除运行代码区:扇区6，扇区7*/
    eStatus = IAP_FLASH_EraseSector(IAP_FLASH_Sector_6);
    if (IAP_FLASH_COMPLETE != eStatus)
    {
        return;
    }
    
    eStatus = IAP_FLASH_EraseSector(IAP_FLASH_Sector_7);
    if (IAP_FLASH_COMPLETE != eStatus)
    {
        return;
    }
    
    return;
}


