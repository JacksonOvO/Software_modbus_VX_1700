/******************************************************************
*版权所有 (C)2012, 南京埃润技术技术有限公司
*
*文件名称:  APPFlash.c
*文件标识:
*内容摘要:
*其它说明:
*当前版本:
*作    者: 徐慧we019
*完成日期:  2013/7/15
*
*修改记录1:
*    修改日期:
*    版 本 号:V1.0
*    修 改 人:徐慧
*    修改内容:
******************************************************************/

/******************************************************************
*                             头文件                              *
******************************************************************/
#include "APPFlash.h" 
#include "string.h"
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

/******************************************************************
*                          局部函数声明                            *
******************************************************************/

/******************************************************************
*                         全局函数实现                            *
******************************************************************/
/******************************************************************
*函数名称:APPFlashCortexMIapWrite
*功能描述:flash空间写接口，可向flash空间写入长度为4 的倍数的字节数
*输入参数:uiWriteAddr              写操作起始地址
                         pucBufferWrite          写操作缓存buffer
                         usWriteLength           写操作数长度
                         eSlectearse              是否擦除扇区
*输出参数:
*返回值:      E_APP_FLASH_ERROR_NONE                                                 运行正常无误       
                          E_APP_FLASH_ERROR_DSTADDR                                          目标地址错误
                          E_APP_FLASH_ERROR_DATA_BUFF_NULL                               源数据buffer为空 
                          E_APP_FLASH_ERROR_COUNT                                              数据长度计数错误
                          E_APP_FLASH_ERROR_PARA                                                入参错误
                          E_APP_FLASH_ERROR_ERASE                                              擦除操作失败
*其它说明:
*修改日期    版本号   修改人    修改内容
*---------------------------------------------------
*2013/07/17                             xuhui  we019 
******************************************************************/
GwAppFlashDriverError_e APPFlashCortexMIapWrite (uint32_t uiWriteAddr,uint8_t *pucBufferWrite, uint16_t usWriteLength, APPFlashSletct_e eSlectearse)
{
    uint16_t i;
    uint8_t ucDstSector = 0;/*目标扇区号*/
    uint32_t *puiWriteData = NULL;
    uint16_t usWriteCount = 0;

    FLASH_Status status = FLASH_COMPLETE;

    /*判断缓存是否为空*/
    if (NULL == pucBufferWrite)
    {
        return E_APP_FLASH_ERROR_DATA_BUFF_NULL; 
    }

    /*判断写操作数据长度是否为4 的倍数*/
    if (APP_FLASH_COPY_BYTE_RIGHT != (usWriteLength%4))
    {
        return E_APP_FLASH_ERROR_COUNT; 
    }

    /*判断是否需要擦除扇区参数*/
    if (eSlectearse > E_APP_FLASH_SLETCT_NOT_EARSE)
    {
        return E_APP_FLASH_ERROR_PARA;
    }

    /*判断写操作地址属于哪个扇区*/
    if ((uiWriteAddr >= APP_FLASH_GATEWAY_INFO_AREA_START) && (uiWriteAddr <= APP_FLASH_GATEWAY_INFO_AREA_END))
    {
        /*扇区一，配置信息区域*/
        ucDstSector = FLASH_Sector_1;      
    }

    if ((uiWriteAddr >= APP_FLASH_SLAVE_COUNT_START) && (uiWriteAddr <= APP_FLASH_SLAVE_INFO__END))
    {
        /*扇区二，设备描述文件区域*/
        ucDstSector = FLASH_Sector_2;
    }

    if ((uiWriteAddr >= APP_FLASH_MISCELLANE_AREA_START) && (uiWriteAddr <= APP_FLASH_MISCELLANE_AREA_END))
    {
        /*扇区三，杂项信息及升级文件区域*/
        ucDstSector = FLASH_Sector_3;
    }

    if (uiWriteAddr >= APP_FLASH_CODE_BACKUP_AREA_START)
    {
        /*扇区六，备份区*/
        ucDstSector = FLASH_Sector_6;
    }

    usWriteCount = usWriteLength/4;

    /*关闭所有中断*/
    asm ("CPSID   I");
    /*清除错误的标志位*/
    FLASH->SR |= CLEAR_FLASH_ERROR_FLAG;

    /*解锁*/
    FLASH_Unlock();

    /*判断是否擦除*/
    switch(eSlectearse)
    {
    /*不擦除*/
    case E_APP_FLASH_SLETCT_NOT_EARSE:        
    {
        break;
    }
    /*擦除*/
    case E_APP_FLASH_SLETCT_EARSE:               
    {
        status = FLASH_EraseSector(ucDstSector,VoltageRange_3);
        if (FLASH_COMPLETE != status)
        {
            /*上锁*/
            FLASH_Lock();
            /*打开所有中断*/
            asm ("CPSIE   I");

            return E_APP_FLASH_ERROR_ERASE;
        }
        /*如果起始地址为备份区入口地址，则擦除扇区6和扇区7*/
        if (ucDstSector == FLASH_Sector_6)
        {
            status = FLASH_EraseSector(FLASH_Sector_7,VoltageRange_3);
            if (FLASH_COMPLETE != status)
            {
                /*上锁*/
                FLASH_Lock();
                /*打开所有中断*/
                asm ("CPSIE   I");

                return E_APP_FLASH_ERROR_ERASE;
            }
        }
        break;
    }
    default:
    {        
        /*上锁*/
        FLASH_Lock();
        /*打开所有中断*/
        asm ("CPSIE   I");

        return E_APP_FLASH_ERROR_ERASE;        
    }        
    }

    /*将入参pucBufferWrite转化为32位指针*/
    puiWriteData = (uint32_t *)pucBufferWrite;

    /*循环调用FLASH_ProgramWord完成缓存数组的写入*/
    for(i = 0; i < usWriteCount; i++)
    {
        /*一次写入一个32 数据*/
        status = FLASH_ProgramWord(uiWriteAddr, *puiWriteData);
        if (FLASH_COMPLETE != status)
        {
            /*上锁*/
            FLASH_Lock();
            /*打开所有中断*/
            asm ("CPSIE   I");

            return E_APP_FLASH_ERROR_COPY;
        }
        
        /*入参缓存数组为8位，指针转换为32位后，缓存地址应自加4*/
        uiWriteAddr = uiWriteAddr + APP_FLASH_ADDRESS_ADD;
        puiWriteData = puiWriteData + APP_FLASH_ADDRESS_POINT_ADD;
    }

    /*上锁*/
    FLASH_Lock();

    /*打开所有中断*/
    asm ("CPSIE   I");

    return E_APP_FLASH_ERROR_NONE;
}

/******************************************************************
*函数名称:APPFlashCortexMIapRead 
*功能描述:flash空间读接口，可从flash中读取数据
*输入参数:uint32_t uiReadAddr       读取首地址
                pucBufferRead            读取数据存放缓存
                usReadLength             读取数据长度
*输出参数:
*返回值:E_APP_FLASH_ERROR_DSTADDR
                   E_APP_FLASH_ERROR_DATA_BUFF_NULL
                   E_APP_FLASH_ERROR_DATA_LONG_NULL
                   E_APP_FLASH_ERROR_NONE
*其它说明:
*修改日期    版本号   修改人    修改内容
*---------------------------------------------------
*2013/07/17                            xuhui  we019 
******************************************************************/
GwAppFlashDriverError_e APPFlashCortexMIapRead (uint32_t uiReadAddr, uint8_t *pucBufferRead, uint16_t usReadLength)
{
    /*判断读操作是否在可读取区域*/
    if ((uiReadAddr + usReadLength) > (APP_FLASH_MISCELLANE_AREA_END + 1))
    {
        return E_APP_FLASH_ERROR_DSTADDR;
    } 

    /*判断读取缓存是否为空*/
    if (NULL == pucBufferRead)
    {
        return E_APP_FLASH_ERROR_DATA_BUFF_NULL; 
    }

    /*判断读取操作长度是否大于0*/
    if (usReadLength <= APP_FLASH_READ_LENGTH_ZERO)
    {
        return E_APP_FLASH_ERROR_DATA_LONG_NULL;        
    }

    /*拷贝数据到用户缓存*/
    memcpy(pucBufferRead, (BYTE_APP_FLASH *)uiReadAddr, usReadLength);
    
    return E_APP_FLASH_ERROR_NONE;
}

GwAppFlashDriverError_e APPFlashEraseSector(uint32_t uiSectorStartAddr)
{
    uint8_t ucDstSector = 0;/*目标扇区号*/
    FLASH_Status eStatus = FLASH_COMPLETE;

    /*判断写操作地址属于哪个扇区*/
    if ((uiSectorStartAddr >= APP_FLASH_GATEWAY_INFO_AREA_START) && (uiSectorStartAddr <= APP_FLASH_GATEWAY_INFO_AREA_END))
    {
        /*扇区一，配置信息区域*/
        ucDstSector = FLASH_Sector_1;      
    }

    if ((uiSectorStartAddr >= APP_FLASH_SLAVE_COUNT_START) && (uiSectorStartAddr <= APP_FLASH_SLAVE_INFO__END))
    {
        /*扇区二，设备描述文件区域*/
        ucDstSector = FLASH_Sector_2;
    }

    if ((uiSectorStartAddr >= APP_FLASH_MISCELLANE_AREA_START) && (uiSectorStartAddr <= APP_FLASH_MISCELLANE_AREA_END))
    {
        /*扇区三，杂项信息及升级文件区域*/
        ucDstSector = FLASH_Sector_3;
    }

    if (uiSectorStartAddr >= APP_FLASH_CODE_BACKUP_AREA_START)
    {
        /*扇区六，备份区*/
        ucDstSector = FLASH_Sector_6;
    }

    /*关闭所有中断*/
    asm ("CPSID   I");
    /*清除错误的标志位*/
    FLASH->SR |= CLEAR_FLASH_ERROR_FLAG;

    /*解锁*/
    FLASH_Unlock();
    eStatus = FLASH_EraseSector(ucDstSector,VoltageRange_3);
    if (FLASH_COMPLETE != eStatus)
    {
        /*上锁*/
        FLASH_Lock();
        /*打开所有中断*/
        asm ("CPSIE   I");
    
        return E_APP_FLASH_ERROR_ERASE;
    }
    /*上锁*/
    FLASH_Lock();
    /*打开所有中断*/
    asm ("CPSIE   I");

    return E_APP_FLASH_ERROR_NONE;
}
