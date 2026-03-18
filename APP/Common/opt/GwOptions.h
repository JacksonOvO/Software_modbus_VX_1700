/******************************************************************
*版权所有 (C)2012, 南京埃润技术技术有限公司
*
*文件名称:  GwOptions.h
*文件标识:
*内容摘要:
*其它说明:
*当前版本:
*作    者: 
*完成日期:  2012/10/22
*
*修改记录1:
*    修改日期:
*    版 本 号:
*    修 改 人:
*    修改内容:
******************************************************************/

#ifndef _GW_OPTIONS_H
#define  _GW_OPTIONS_H

/******************************************************************
*                             头文件                              *
******************************************************************/

/******************************************************************
*                            常量                                 *
******************************************************************/

/******************************************************************
*                           宏定义                                *
******************************************************************/
/*支持的适配器类型*/
#ifndef ADAPTER_SUPPORT_ETHERCAT
#define  ADAPTER_SUPPORT_ETHERCAT (2)  /*支持EtherCAT适配器*/
#endif

/*PLC通信方式*/
#ifndef GW_PLC_COMMUNICATION_ETHERCAT
#define  GW_PLC_COMMUNICATION_ETHERCAT 2 /* 通信方式*/
#endif


/* 选择支持的OS */
#ifndef GW_SUPPORT_UCOSIII
#define  GW_SUPPORT_UCOSIII 1   /* 支持UCOSIII 操作系统*/
#endif        
#ifndef GW_SUPPORT_OS
#define  GW_SUPPORT_OS GW_SUPPORT_UCOSIII
#endif

/* 与从站之间的通信类型 */
#ifndef GW_SLAVE_STATION_COMMUNICATION_MODBUS_485_RTU 
#define  GW_SLAVE_STATION_COMMUNICATION_MODBUS_485_RTU 1 /*modbus 485 (RTU) */
#endif
#ifndef GW_SLAVE_STATION_COMMUNICATION_METHOD 
#define GW_SLAVE_STATION_COMMUNICATION_METHOD GW_SLAVE_STATION_COMMUNICATION_MODBUS_485_RTU
#endif

/* 配置文件保存介质 */
#ifndef GW_CONFIG_FILE_SAVE_EEROM
#define GW_CONFIG_FILE_SAVE_EEROM 1   /*EEROM*/ 
#endif
#ifndef GW_CONFIG_FILE_SAVE_FLASH
#define GW_CONFIG_FILE_SAVE_FLASH 2   /*FLASH*/ 
#endif
#ifndef GW_CONFIG_FILE_SAVE_METHOD
#define GW_CONFIG_FILE_SAVE_METHOD GW_CONFIG_FILE_SAVE_FLASH
#endif

/*网关通信波特率*/
#ifndef GW_DEFAULT_COMMCATION_BAUD
#define GW_DEFAULT_COMMCATION_BAUD   ( 6000000 ) /*单位HZ*/
#endif 

/*网关配置宏定义*/
#ifndef GW_CONFIG_BAUD_ENABLED
#define GW_CONFIG_BAUD_ENABLED       0
#endif

/*从站分配起始站号*/
#ifndef SLAVE_START_STATION_NUM
#define SLAVE_START_STATION_NUM      1
#endif

/*主站九位模式使用地址,暂定*/
#ifndef MASTER_ADDRESS_NINE_MODE
#define MASTER_ADDRESS_NINE_MODE   0xFE
#endif
/*从站站九位模式使用地址,暂定*/
#ifndef SLAVE_ADDRESS_NINE_MODE
#define SLAVE_ADDRESS_NINE_MODE   0xFD
#endif

#ifndef GW_WAIT_TIME
#define GW_WAIT_TIME  ( 1 )        /* 单位秒*/
#endif

/*主单片机支持类型*/
#ifndef MCU_SUPPORT_STM32F2
#define  MCU_SUPPORT_STM32F2    1
#endif

/*与PC之间通信方式*/
#ifndef GW_CONFIGURATION_COMMUNICATION_SOCKET     
#define GW_CONFIGURATION_COMMUNICATION_SOCKET 1 /*socket*/
#endif
#ifndef GW_CONFIGURATION_COMMUNICATION_ETHERCAR     
#define GW_CONFIGURATION_COMMUNICATION_ETHERCAR 2 /*EtherCAT SDO*/
#endif


/* 硬件版本预编译宏定义*/
#ifndef GW_SUPPORT_HARD_VERSION_1_1_0_0
#define  GW_SUPPORT_HARD_VERSION_1_1_0_0     0   
#endif

#ifndef GW_SUPPORT_HARD_VERSION_1_2_0_0
#define  GW_SUPPORT_HARD_VERSION_1_2_0_0     1   
#endif

#if (ADAPTER_SUPPORT_TYPE == ADAPTER_SUPPORT_ETHERCAT)
/* 与PLC之间的通信类型 */
#ifndef GW_PLC_COMMUNICATION_METHOD
#define  GW_PLC_COMMUNICATION_METHOD GW_PLC_COMMUNICATION_ETHERCAT
#endif 

/* 与组态软件之间的通信类型 */
#ifndef GW_CONFIGURATION_COMMUNICATION_METHOD
#define  GW_CONFIGURATION_COMMUNICATION_METHOD GW_CONFIGURATION_COMMUNICATION_ETHERCAR
#endif

#ifndef MCU_SUPPORT_METHOD
#define  MCU_SUPPORT_METHOD  MCU_SUPPORT_STM32F2
#endif

#ifndef CONFIG_ETHERCAT_SEND_TIMEOUT
#define CONFIG_ETHERCAT_SEND_TIMEOUT   (2000)/*ET1100发送组态消息超时时间*/
#endif 

#ifndef GW_SUPPORT_HARD_VERSION
#define  GW_SUPPORT_HARD_VERSION GW_SUPPORT_HARD_VERSION_1_2_0_0
#endif

/* 升级程序IAP在FLASH中的地址*/
#ifndef GW_UPGRADE_AREA_START
#define  GW_UPGRADE_AREA_START 0x00078001         /*升级接口开始地址*/
#endif
#ifndef ETHERCAT_ADAPTER_UPGRADE_AREA_START
#define  ETHERCAT_ADAPTER_UPGRADE_AREA_START 0x0800C401         /*升级接口开始地址*/
#endif

/* 无效的对象字典相对地址*/
#ifndef DICTIONARYSUBINDEX_INVALID_RELATIVE_ADDR 
#define DICTIONARYSUBINDEX_INVALID_RELATIVE_ADDR 0xFF
#endif


#endif

/******************************************************************
*                           数据类型                              *
******************************************************************/

/******************************************************************
*                           全局变量声明                          *
******************************************************************/

/******************************************************************
*                         全局函数声明                            *
******************************************************************/
/* 保存modbus处理错误，hardfault 现场数据 */
//#define SAVE_FAULT_INFOMATION

/*实时性测试与编译宏,测试时开启 */
#define REAL_TIME_TEST

/*从站通信状态测试宏定义，测试时开启*/
#define SLAVE_COMMCATIONSTATUS_TEST

#define ETHERCAT_CHECK_OFF     (0)
#endif


