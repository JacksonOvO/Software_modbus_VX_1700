/******************************************************************
*版权所�? (C)2012, 南京埃润技�?技�?有限�?�?
*
*文件名称:  APPFlash.h
*文件标识:
*内�?�摘�?:
*其它说明:
*当前版本:
*�?    �?: 徐慧 we019
*完成日期:  2013/7/15
*
*�?改�?�录1:
*    �?改日�?:
*    �? �? �?:V1.0
*    �? �? �?:徐慧
*    �?改内�?:
******************************************************************/

#ifndef _ST_IAP_FLASH_H
#define  _ST_IAP_FLASH_H

/******************************************************************
*                             头文�?                              *
******************************************************************/
#include "stm32f2xx_flash.h"
/******************************************************************
*                            常量                                 *
******************************************************************/

/******************************************************************
*                           宏定�?                                *
******************************************************************/     
    
/*定义flash写操作可执�?�数�?长度*/
#define APP_FLASH_COPY_BYTE_256         (256)
#define APP_FLASH_COPY_BYTE_512         (512)
#define APP_FLASH_COPY_BYTE_1024        (1024)
#define APP_FLASH_COPY_BYTE_4096        (4096)
    
/*定义读写操作数据长度*/
#define APP_FLASH_READ_LENGTH_ZERO       (0)

/*定义地址�?加量*/
#define APP_FLASH_ADDRESS_ADD              (0x04)

/*定义指针地址偏移�?*/
#define APP_FLASH_ADDRESS_POINT_ADD        (0x01)

/*定义判断写操作数数据长度�?否为4 的倍数*/
#define APP_FLASH_COPY_BYTE_RIGHT        (0)

/* FLASH写入字边界定�?*/
#define APP_FLASH_WRITE_WORD_LENGTH (4)
    

/*定义Flash空间分区地址*/
#define  APP_FLASH_GATEWAY_INFO_AREA_START              (0x08004000)        /*网关信息区入口地址*/
#define  APP_FLASH_GATEWAY_INFO_AREA_END                (0x08007FFF)      /*网关信息区截止地址*/
#define  APP_FLASH_SLAVE_COUNT_START      (0x08008000)        /*从站信息区入口地址*/
#define  APP_FLASH_SLAVE_INFO_START      (0x08008010)        /*从站信息区入口地址*/
#define  APP_FLASH_SLAVE_INFO__END        (0x0800BFFF)       /*从站信息区截止地址*/
#define  APP_FLASH_MISCELLANE_AREA_START         (0x0800C000)       /*杂项信息区入口地址*/
#define  APP_FLASH_MISCELLANE_AREA1_START         (0x0800D000)
#define  APP_FLASH_MISCELLANE_AREA_END           (0x0800FFFF)       /*杂项信息区截止地址*/
#define  APP_FLASH_CODE_BACKUP_AREA_START        (0x08040000)     /*代码备份区入口地址*/

/*初�?�化FLASH->SR，清除标志位*/
#define CLEAR_FLASH_ERROR_FLAG          (0xC0)

/* 杂项数据最大大�?*/
#define APP_FLASH_MAX_PROGRAM_UPGRADE_PACKAGE_COUNT       (832) /*最大程序升级包�?�?(192 *1024)/256 = 768*/
#define APP_FLASH_MAX_DEVICEINFO_UPGRADE_PACKAGE_COUNT    (64) /*最大�?��?�描述文件包�?�?(32 *1024)/256 = 128*/
#define APP_FLASH_MAX_MISCELLANEOUS_UPGRADE_PACKAGE_COUNT (128) /*最大杂项数�?包个�?(32 *1024)/256 = 128*/


/******************************************************************
*                           数据类型                              *
******************************************************************/
typedef unsigned char BYTE_APP_FLASH;

typedef enum  
{
   E_APP_FLASH_ERROR_NONE = 0 ,                         /*运�?�无错�??*/
   E_APP_FLASH_ERROR_UP_GRADE_PARA_ERROR,               /*升级接口入参错�??*/
   /*iap命令返回�?*/ 
   E_APP_FLASH_ERROR_COMMAND,                          /*无效命令*/
   E_APP_FLASH_ERROR_SRCADDR,                          /*源地址没有以字为边�?*/
   E_APP_FLASH_ERROR_DSTADDR,                          /*�?标地址错�??*/
   E_APP_FLASH_ERROR_SERIAL_NUM,                     /*序列号不连续*/
   E_APP_FLASH_ERROR_SRCADDR_MAPPE,                   /*源地址没有在存储器映射�?�?映射*/
   E_APP_FLASH_ERROR_DSTADDR_MAPPE,                   /*�?标地址没有在存储器映射�?�?映射*/
   E_APP_FLASH_ERROR_COUNT,                            /*字节计数不是一�?4的倍数或是一�?非法�?*/
   E_APP_FLASH_ERROR_SECTOR,                           /*扇区号无�?*/
   E_APP_FLASH_ERROR_SECTOR_NOTBLANK,                 /*扇区非空*/
   E_APP_FLASH_ERROR_WRITE_PREPARE,                   /*没有进�?�写准�?�操�?*/
   E_APP_FLASH_ERROR_COMPARE,                          /*源和�?标数�?不相�?*/
   E_APP_FLASH_ERROR_BUSY,                             /*Flash编程�?件接口忙*/
   /*读写操作返回�?*/
   E_APP_FLASH_ERROR_PREPARE,                          /*准�?�扇区错�?*/
   E_APP_FLASH_ERROR_ERASE,                             /*擦除扇区错�??*/
   E_APP_FLASH_ERROR_COPY,                             /*复制操作错�??*/
   E_APP_FLASH_ERROR_DATA_BUFF_NULL,                  /*缓存区地址为空*/
   E_APP_FLASH_ERROR_DATA_LONG_NULL,                   /*缓存区数�?长度为空*/
   E_APP_FLASH_ERROR_PARA,                             /*缓存区数�?长度为空*/
   E_APP_FLASH_ERROR_BUTT
} GwAppFlashDriverError_e;


typedef enum  
{
    E_APP_FLASH_SLETCT_EARSE = 0,          /*选择擦除扇区*/
    E_APP_FLASH_SLETCT_NOT_EARSE,         /*选择不擦除扇�?*/
    E_APP_FLASH_SLETCT_BUTT
}APPFlashSletct_e;

GwAppFlashDriverError_e APPFlashCortexMIapWrite (uint32_t uiWriteAddr,uint8_t *pucBufferWrite, uint16_t usWriteLength, APPFlashSletct_e eSlectearse);
GwAppFlashDriverError_e APPFlashCortexMIapRead (uint32_t uiReadAddr, uint8_t *pucBufferRead, uint16_t usReadLength);
GwAppFlashDriverError_e APPFlashEraseSector(uint32_t uiSectorStartAddr);

#endif
