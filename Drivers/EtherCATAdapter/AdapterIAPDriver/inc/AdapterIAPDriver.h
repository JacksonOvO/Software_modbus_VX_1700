/******************************************************************
*版权所有 (C)2012, 南京埃润技术技术有限公司
*
*文件名称:  AdapterIAPDriver.h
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

#ifndef ADAPTER_IAP_H
#define ADAPTER_IAP_H

/******************************************************************
*                             头文件                              *
******************************************************************/

/******************************************************************
*                            常量                                 *
******************************************************************/

/******************************************************************
*                           宏定义                                *
******************************************************************/
#define IAP_PERIPH_BASE           ((IAP_uint32_t)0x40000000) /*!< Peripheral base address in the alias region */
#define IAP_AHB1PERIPH_BASE       (IAP_PERIPH_BASE + 0x00020000)
#define IAP_FLASH_R_BASE          (IAP_AHB1PERIPH_BASE + 0x3C00)
#define IAP_FLASH               ((IAP_FLASH_TypeDef *) IAP_FLASH_R_BASE)
#define IAP_FLASH_CR_LOCK         ((IAP_uint32_t)0x80000000)
#define IAP_FLASH_KEY1               ((IAP_uint32_t)0x45670123)
#define IAP_FLASH_KEY2               ((IAP_uint32_t)0xCDEF89AB)
#define IAP_FLASH_PSIZE_WORD           ((IAP_uint32_t)0x00000200)
#define IAP_CR_PSIZE_MASK              ((IAP_uint32_t)0xFFFFFCFF)
#define IAP_SECTOR_MASK               ((IAP_uint32_t)0xFFFFFF07)
#define IAP_FLASH_CR_SER              ((IAP_uint32_t)0x00000002)
#define IAP_FLASH_CR_STRT             ((IAP_uint32_t)0x00010000)
#define IAP_FLASH_CR_PG               ((IAP_uint32_t)0x00000001)
#define IAP__IO    volatile                  /*!< defines 'read / write' permissions   */
#define IAP_FLASH_FLAG_BSY             ((IAP_uint32_t)0x00010000)  /*!< FLASH Busy flag */ 
#define IAP_FLASH_FLAG_EOP                 ((IAP_uint32_t)0x00000001)  /*!< FLASH End of Operation flag */
#define IAP_FLASH_FLAG_OPERR               ((IAP_uint32_t)0x00000002)  /*!< FLASH operation Error flag */
#define IAP_FLASH_FLAG_WRPERR              ((IAP_uint32_t)0x00000010)  /*!< FLASH Write protected error flag */
#define IAP_FLASH_FLAG_PGAERR              ((IAP_uint32_t)0x00000020)  /*!< FLASH Programming Alignment error flag */
#define IAP_FLASH_FLAG_PGPERR              ((IAP_uint32_t)0x00000040)  /*!< FLASH Programming Parallelism error flag  */
#define IAP_FLASH_FLAG_PGSERR              ((IAP_uint32_t)0x00000080)  /*!< FLASH Programming Sequence error flag  */
#define IAP_FLASH_Sector_0                 ((IAP_uint16_t)0x0000) /*!< Sector Number 0 */
#define IAP_FLASH_Sector_4                ((IAP_uint16_t)0x0020) /*!< Sector Number 4 */
#define IAP_FLASH_Sector_5                ((IAP_uint16_t)0x0028) /*!< Sector Number 5 */
#define IAP_FLASH_Sector_6     ((IAP_uint16_t)0x0030) /*!< Sector Number 6 */
#define IAP_FLASH_Sector_7     ((IAP_uint16_t)0x0038) /*!< Sector Number 7 */

#define IAP_BUFFER_SIZE                   (256)      /*更新包长度256字节*/
#define IAP_CODE_AREA_1_MAX_WRITE_PACKAGE_COUNT     (64)   /*扇区0更新包个数*/
#define IAP_CODE_AREA_2_MAX_WRITE_PACKAGE_COUNT     (768)  /*扇区4和扇区5更新包个数*/
#define IAP_FLASH_CODE_BACKUP_AREA_START        (0x08040000)     /*备份代码区入口地址*/
#define IAP_FLASH_CODE_BACKUP_AREA_END        (0x0807FFFF)     /*备份代码区入口地址*/
#define IAP_FLASH_CODE_AREA_1_START             (0x08000000)     /*运行代码区扇区0起始地址*/
#define IAP_FLASH_CODE_AREA_1_END               (0x08003FFF)     /*运行代码区扇区0结束地址*/
#define IAP_FLASH_CODE_AREA_2_START             (0x08010000)     /*运行代码区扇区4起始地址*/
#define IAP_FLASH_CODE_AREA_2_END               (0x0803FFFF)     /*运行代码区扇区4结束地址*/
#define IAP_COPY_LENGTH                       (4) /*一次复制四个字节*/
#define IAP_ADDRESS_OFFSET_ONE               (1) /*地址偏移*/
#define IAP_PACKAGE_WRITE_COUNT              (64) /*单个更新包需写入64次才能够写完*/
#define IAP_GPIOC_BASE            (IAP_AHB1PERIPH_BASE + 0x0800)
#define IAP_GPIOC               ((IAP_GPIO_TypeDef *) IAP_GPIOC_BASE)
#define IAP_GPIO_Pin_0          ((IAP_uint16_t)0x0001)  /* Pin 0 selected */

/******************************************************************
*                           数据类型                              *
******************************************************************/
typedef unsigned short IAP_uint16_t;
typedef unsigned char IAP_uint8_t;
typedef unsigned int IAP_uint32_t;
/* NULL pointer */
#ifndef NULL
#define NULL ((void*) 0)
#endif

typedef struct
{
  IAP__IO IAP_uint32_t ACR;      /*!< FLASH access control register, Address offset: 0x00 */
  IAP__IO IAP_uint32_t KEYR;     /*!< FLASH key register,            Address offset: 0x04 */
  IAP__IO IAP_uint32_t OPTKEYR;  /*!< FLASH option key register,     Address offset: 0x08 */
  IAP__IO IAP_uint32_t SR;       /*!< FLASH status register,         Address offset: 0x0C */
  IAP__IO IAP_uint32_t CR;       /*!< FLASH control register,        Address offset: 0x10 */
  IAP__IO IAP_uint32_t OPTCR;    /*!< FLASH option control register, Address offset: 0x14 */
} IAP_FLASH_TypeDef;


typedef struct
{
  IAP__IO IAP_uint32_t MODER;    /*!< GPIO port mode register,               Address offset: 0x00      */
  IAP__IO IAP_uint32_t OTYPER;   /*!< GPIO port output type register,        Address offset: 0x04      */
  IAP__IO IAP_uint32_t OSPEEDR;  /*!< GPIO port output speed register,       Address offset: 0x08      */
  IAP__IO IAP_uint32_t PUPDR;    /*!< GPIO port pull-up/pull-down register,  Address offset: 0x0C      */
  IAP__IO IAP_uint32_t IDR;      /*!< GPIO port input data register,         Address offset: 0x10      */
  IAP__IO IAP_uint32_t ODR;      /*!< GPIO port output data register,        Address offset: 0x14      */
  IAP__IO IAP_uint32_t BSRRL;    /*!< GPIO port bit set/reset low register,  Address offset: 0x18      */
  IAP__IO IAP_uint32_t BSRRH;    /*!< GPIO port bit set/reset high register, Address offset: 0x1A      */
  IAP__IO IAP_uint32_t LCKR;     /*!< GPIO port configuration lock register, Address offset: 0x1C      */
  IAP__IO IAP_uint32_t AFR[2];   /*!< GPIO alternate function registers,     Address offset: 0x24-0x28 */
} IAP_GPIO_TypeDef;

/*固化的相关Flash操作函数返回值类型*/
typedef enum
{ 
  IAP_FLASH_BUSY = 1,
  IAP_FLASH_ERROR_PGS,
  IAP_FLASH_ERROR_PGP,
  IAP_FLASH_ERROR_PGA,
  IAP_FLASH_ERROR_WRP,
  IAP_FLASH_ERROR_PROGRAM,
  IAP_FLASH_ERROR_OPERATION,
  IAP_FLASH_COMPLETE
}IAP_FLASH_Status;

/******************************************************************
*                           全局变量声明                          *
******************************************************************/

/******************************************************************
*                         全局函数声明                            *
******************************************************************/

#endif


