/******************************************************************
*版权所有 (C)2012, 南京埃润技术技术有限公司
*
*文件名称:  Scan.h
*文件标识:
*内容摘要:
*其它说明:
*当前版本:
*作    者: 
*完成日期:  2012/10/12
*
*修改记录1:
*    修改日期:
*    版 本 号:
*    修 改 人:
*    修改内容:
******************************************************************/

#ifndef _SCAN_H_
#define _SCAN_H_


/******************************************************************
*                             头文件                              *
******************************************************************/
#include <stdint.h> 
#include "GwOptions.h"
#include "ComTypes.h"
#if GW_SUPPORT_OS == GW_SUPPORT_UCOSIII
#include "os.h"
#endif

/******************************************************************
*                            常量                                 *
******************************************************************/

/******************************************************************
*                           宏定义                                *
******************************************************************/
/* 扫描数据区大小*/
#define MAX_SCAN_DATA_INFO_LENGTH 10*1024

/*配置信息数据区大小*/
#define MAX_SLAVE_CONFIG_DATA_INFO_LENGTH   3*1024

/*网关最大告警数据个数*/
#define MAX_GATE_WAY_WARN_DATA_COUNT 16

/* 周期性数据最大长度 */
#define MAX_CYCLIC_DATA_LENGTH (600)

/* 周期性数据最大长度（不包括布尔类型的数据） */
#define MAX_CYCLIC_DATA_LENGTH_EXCLUDE_BOOL (600)

/*等待锁超时时间*/
#define PEND_MUTEX_TIMEOUT   0

/* 单字节的BIT起始位置*/
/* BEGIN: Modified by , 2012/12/18 PN:PLC显示的BIT位与通道的BIT位不对应，偏移了一位 */
/*
#define ONE_CHAR_BIT_START 1
*/
#define ONE_CHAR_BIT_START 0
/* END:   Modified by , 2012/12/18    */

/* 单字节的BIT结束位置*/
/* BEGIN: Modified by , 2012/12/18 PN:PLC显示的BIT位与通道的BIT位不对应，偏移了一位 */
/*
#define ONE_CHAR_BIT_END 8
*/
#define ONE_CHAR_BIT_END 7
/* END:   Modified by , 2012/12/18    */

/* 数字量读取的PLC字节个数*/
#define SCAN_PLC_DIGITAL_READ_COUNT 1

/* 模拟量读取的PLC字节个数*/
#define SCAN_PLC_ANALOG_READ_COUNT 2

/* 模拟量写入的PLC字节个数*/
#define SCAN_PLC_ANALOG_WRITE_COUNT 2

/*从站个数16*/
#define SLAVECOUNT16    (16)
/*从站个数32*/
#define SLAVECOUNT32    (32)
/*16个站全部处于断开状态*/
#define SLAVE_COUNT_16_ALL_DISCONNECTED  ( 0xFFFF )

/* PLC下行数据没有清空*/
#define PLC_DOWN_DATA_NOT_CLEAR (0)
#define PLC_DOWN_DATA_CLEARED (1)

/* PLC地址设置状态*/
#define   PLC_ADDR_SET_NONE (0) /* PLC地址没有设置*/
#define   PLC_ADDR_SET_OK (1) /* PLC地址已经设置*/

/* 输出诊断状态*/
#define OUT_PUT_DIAGNOSIS_NONE (0) /* 没有输出诊断*/
#define OUT_PUT_DIAGNOSIS_DOING (1) /* 输出诊断进行中*/
#define OUT_PUT_DIAGNOSIS_COMPLETE (2) /* 输出诊断完成*/

/* 从站扫描任务状态*/
#define SCAN_SLAVE_TASK_STATUS_NONE (0) /* 初始状态*/
#define SCAN_SLAVE_TASK_STATUS_STOP (1) /* 停止指示*/
#define SCAN_SLAVE_TASK_STATUS_STOP_COMPLETE (2) /* 已经停止状态*/
#define SCAN_SLAVE_TASK_STATUS_RESTART (3) /* 重新启动指示*/

/*PLC交互任务状态*/
#define SCAN_PLC_TASK_STATUS_NONE (0) /* 初始状态*/
#define SCAN_PLC_TASK_STATUS_STOP (1) /* 停止指示*/
#define SCAN_PLC_TASK_STATUS_STOP_COMPLETE (2) /* 已经停止状态*/
#define SCAN_PLC_TASK_STATUS_RESTART (3) /* 重新启动指示*/


/* 网关所有扫描任务启动状态*/
#define GATE_WAY_SCAN_TASKS_NOT_START (0) /* 没有启动*/
#define GATE_WAY_SCAN_TASKS_STARTED (1) /* 已经启动*/

/* 任务等待时间*/
#define SCAN_TASK_DELAY_TIME (1) /* 消息跟踪没有开启时的延时时间-1ms*/
#define SCAN_TASK_DELAY_TIME_MESSAGE_TRACE (5) /* 消息跟踪没有开启后的延时时间-5ms*/
#define GATEWAYSELF_SCAN_TASK_DELAY_TIME (10) /*自处理任务延时-10ms*/

/* 从站刷新时间 */
/* DO,AO等输出模块，当PLC数据保持不变的时候，
也要定时刷新输出 ,单位为ms */
#define SLAVE_DOWN_DATA_REFRESH_TIME    (100)

/* 从站告警清除标记*/
#define SLAVE_WARN_NOT_CLEAR (1)
#define SLAVE_WARN_HAS_CLEAR (2)

/*切换EtherCAT主站状态错误码标记*/
#define BOTTOM_BUS_ERR_NONE   (0)
#define BOTTOM_BUS_ERR_HAPPEN  (1)
#define BOTTOM_BUS_ERR_HANDDLE  (2)


#define ECAT_DATALINK_STATUS_OFFSET  (0x110)

/******************************************************************
*                           数据类型                              *
******************************************************************/
/* 扫描策略定义 */
typedef enum
{
    E_GW_SCAN_STRATEGY_NORMAL = 0, /* 正常扫描，所有模块的扫描速度相同 */
    E_GW_SCAN_STRATEGY_INCLUDE_SPEED, /* 扫描过程中考虑高速模块 */
    E_GW_SCAN_STRATEGY_INCLUDE_SYNC, /* 扫描过程中考虑同步模块 */
    E_GW_SCAN_STRATEGY_INCLUDE_SPEEND_AND_SYNC, /* 扫描过程中考虑高速模块和同步模块 */
    E_GW_SACN_STRATEGY_BUTT
}ScanStrategy_e;
/* 扫描数据类型 */
typedef enum
{
    E_SCAN_DATA_TYPE_GW_WARN = 0,  /* 网关告警数据 */
    E_SCAN_DATA_TYPE_GW_DIAGNOSIS,  /* 网关诊断信息 */
    E_SCAN_DATA_TYPE_SLAVE_SERVICE_DOWN_DIGITAL,  /* 从站下行业务数字量 */
    E_SCAN_DATA_TYPE_SLAVE_SERVICE_DOWN_ANALOG,  /* 从站下行业务模拟量 */
    E_SCAN_DATA_TYPE_SLAVE_SERVICE_UP_DIGITAL,  /* 从站上行业务数字量 */
    E_SCAN_DATA_TYPE_SLAVE_SERVICE_UP_ANALOG,  /* 从站上行业务模拟量 */
    E_SCAN_DATA_TYPE_SLAVE_WARN,  /* 从站告警数据 */
    E_SCAN_DATA_TYPE_SLAVE_DIAGNOSIS,  /* 从站诊断信息 */
    E_SCAN_DATA_TYPE_BUTT 
}ScanDataType_e;

/* 扫描数据更新类型 */
typedef enum
{
    E_SCAN_DATA_UPDATE_TYPE_GW_UP = 0,  /* 网关上行数据更新 */
    E_SCAN_DATA_UPDATE_TYPE_SLAVE_STATION_UP,  /* 从站上行数据更新 */
    E_SCAN_DATA_UPDATE_TYPE_SLAVE_STATION_DOWN,  /* 从站下行数据更新 */    
    E_SCAN_DATA_UPDATE_TYPE_BUTT 
}ScanDataUpdateType_e;

/* 数字量 */
typedef struct
{
    uint8_t ucDataID; /* 需要扫描的数据ID, 从站定义，初始化时获取 */
    uint8_t ucDataBitLength; /* 数据长度，以BIT为单位，固定为1比特 */
    DigitalValue_t tLocalData; /*存储数字量的空间，固定为1字节*/
#if GW_PLC_COMMUNICATION_METHOD == GW_PLC_COMMUNICATION_ETHERCAT
    uint8_t ucStartBit; /*  在对象字典缓冲区地址中的开始BIT位 */
    uint8_t *pucEtherCATDictionaryAddr; /* 对象字典缓冲区地址 */
    uint8_t EtherCATDictionaryAddrSubindex;/*对象字典子索引地址*/
    uint16_t ucEIPStartAddr; /*相对于EIP数据缓冲区基地址的偏移地址*/
    uint8_t ucEIPStartBit; /* 相对于偏移地址的bit位*/
    uint8_t ucReserve1[3]; /* 保留 */
#endif
}DigitalInfo_t;
/* 数字量集合 */
typedef struct
{
    uint8_t ucDataCount; /* 数据个数 */
    uint8_t ucReserve[3]; /* 保留*/
    uint8_t ucEIPAllocByteCountTotal; /* 分配的字节数*/
    DigitalInfo_t *ptDigitalInfo; /* 指向扫描数据区中的起始地址 */
}DigitalGroup_t;
 /* 模拟量 */
typedef struct
{
    uint8_t ucDataID; /* 需要扫描的数据ID, 从站定义，初始化时获取 */
    uint8_t ucDataBitLength; /* 数据长度，以BIT为单位 */
    uint16_t usDataAddr; /* 周期性描数据区中的相对地址，初始化时赋值，数据同步使用 */
    uint8_t ucDataByteLength;  /*数据长度，以BYTE为单位*/
#if GW_PLC_COMMUNICATION_METHOD == GW_PLC_COMMUNICATION_ETHERCAT
    uint8_t ucStartBit; /*  在对象字典缓冲区地址中的开始BIT位 */
    uint8_t EtherCATDictionaryAddrSubindex;/*对象字典子索引地址*/
    uint16_t ucEIPStartAddr; /*相对于EIP数据缓冲区基地址的偏移地址*/
    uint8_t ucEIPAllocByteCount; /* 分配的字节数*/
    uint8_t ucReserve[1]; /* 保留*/
    uint8_t *pucEtherCATDictionaryAddr; /* 对象字典缓冲区地址 */
#endif
}AnalogInfo_t;
/* 模拟量集合 */
typedef struct
{
    uint8_t ucDataCount; /* 数据个数 */
    uint8_t ucReserve[3]; /* 保留*/
    uint8_t ucEIPAllocByteCountTotal; /* 分配的字节数*/
    AnalogInfo_t *ptAnalogInfo; /* 指向扫描数据区中的起始地址 */
}AnalogGroup_t;
/* 网关控制信息 */
typedef struct
{
    uint8_t ucGwStationID; /* 网关站号 */   
    uint8_t ucHasWarnData; /* 网关告警数据存在标记，初始化时设置 */
    uint8_t ucHasDiagnosisData; /* 网关诊断信息存在标记 ，初始化时设置*/
    uint8_t ucPLCLinkStatus; /* PLC连接状态*/
    uint8_t ucPLCDownDataIsClear; /* PLC下行数据是否清空标记*/
    uint8_t ucDynamicDiagnosisPLCAddr; /* 是否需要动态更新诊断信息*/
    uint8_t ucOutPutDiagnosisStatus; /* 输出诊断状态*/
    uint8_t ucScanSlaveTaskStatus; /* 从站扫描任务状态*/
    uint8_t ucScanPLCTaskStatus;   /*PLC交互任务状态*/
    uint8_t ucScanSlaveTasksIsStart; /* 网关扫描任务启动状态*/
    uint8_t ucScanPLCTasksIsStart;   /*PLC交互任务启动状态*/
    uint8_t ucReserve;
    uint32_t uiSlaveBaud; /* 网关与从站之间通信的波特率*/
    uint16_t usSlave1To16CommOriginalStatus;/*1到16站通信原始状态*/
    uint16_t usSlave17To32CommOriginalStatus;/*17到32站通信原始状态*/
#ifdef SLAVE_COMMCATIONSTATUS_TEST
    uint16_t usReadCoilsStatus;/*读线圈结果返回状态*/
    uint16_t usWriteCoilsStatus;/*写线圈结果返回状态*/
    uint16_t usReadRegistersStatus;/*读保持寄存器结果返回状态*/
    uint16_t usWriteRegistersStatus;/*写保持寄存器结果返回状态*/
    uint16_t usReadCoilsFailedCount;/*读线圈失败次数*/
    uint16_t usWriteCoilsFailedCount;/*写线圈失败次数*/
    uint16_t usReadRegistersFailedCount;/*读保持寄存器失败次数*/
    uint16_t usWriteRegistersFailedCount;/*写保持寄存器失败次数*/
    uint16_t usUsartTimeoutCount;/*串口超时失败次数*/
    uint8_t ucReserve2[2];
#endif
    ScanDataStatus_e eDataState; /* 数据状态 */
#if GW_SUPPORT_OS == GW_SUPPORT_UCOSIII
#ifdef REAL_TIME_TEST
    uint16_t osRealTime; /* 实时性时间-单位纳秒*/
    uint8_t ucReserve1[2];
#endif   
    OS_TICK osScanPLCTime; /* PLC扫描时间-单位毫秒*/
    OS_TICK osScanSlaveTime; /* 所有从站扫描时间-单位毫秒*/
    OS_TICK osSlaveLostTime; /* 从站断开到判断为丢失状态的时间-单位毫秒*/    
    OS_TICK osSlaveDownDataRefreshTime; /* 从站输出数据刷新时间-单位毫秒*/    
    OS_TICK osPLCDisconnectTime; /* PLC开始断开的时间-单位毫秒*/    
    OS_TICK osPLCLostTime; /* PLC断开到判断为丢失状态的时间-单位毫秒*/    
#endif
    DigitalGroup_t tWarnDigital; /* 告警数据：数字量 */
    AnalogGroup_t tDiagnosisAnalog; /* 诊断信息：模拟量 */
} GateWayControl_t;
 /* 从站控制信息 */
typedef struct
{
    uint8_t ucSlaveStationID; /* 从站编号*/
    uint8_t ucHasDownData; /* 下行数据存在标记，初始化时 设置*/
    uint8_t ucHasUpData; /* 上行数据存在标记 ，初始化时设置*/
    uint8_t ucHasWarnData; /* 上行告警数据存在标记，初始化时设置 */
    uint8_t ucHasDiagnosisData; /* 上行诊断信息存在标记 ，初始化时设置*/
    uint8_t ucProduceWarnData; /*上行告警数据产生标记*/
    uint8_t ucNotNeedReset; /* 是否需要软复位标记，默认为0，需要软复位*/
    uint8_t ucLinkStatus; /* 从站连接状态*/
    uint8_t ucDiagnosisPLCAddrStatus; /* 从站PLC地址设置状态*/
    uint8_t ucHasClearWarnFlag; /* 从站告警是否清除标记*/
    uint8_t ucReserve[2];
    ScanDataStatus_e eDownDataState; /* 下行数据状态 */
    ScanDataStatus_e eUpDataState; /* 上行数据状态 */
#if GW_SUPPORT_OS == GW_SUPPORT_UCOSIII
    OS_TICK osDisconnectTime; /* 从站断开时间*/
    OS_TICK osDownDataLastUpdateTime; /* 从站最后一次下行数据更新时间*/
#endif
    DigitalGroup_t tDownBusinessDigital; /* 下行业务数据：数字量 */
    AnalogGroup_t tDownBusinessAnalog; /* 下行业务数据：模拟量 */
    DigitalGroup_t tUpBusinessDigital; /* 上行业务数据：数字量 */
    AnalogGroup_t tUpBusinessAnalog; /* 上行业务数据：模拟量 */
    DigitalGroup_t tWarnDigital; /* 告警数据：数字量 */
    AnalogGroup_t tDiagnosisAnalog; /* 诊断信息：模拟量 */   
} SlaveStationControl_t;

typedef uint32_t ConfigQuantity_t; 

typedef struct
{
    uint8_t ucConfigID; /* 需要扫描的数据ID, 从站定义，初始化时获取 */
    uint8_t ucDataBitLength; /* 数据长度，以BIT为单位，固定为1比特 */
    uint8_t ucReserve1[2]; /* 保留 */
    uint8_t *pucConfigDataStartAddr; /*存储数字量的空间，固定为1字节*/
}ConfigInfo_t;

/* 配置信息集合 */
typedef struct
{
    uint8_t ucConfigCount; /* 数据个数 */
    uint8_t ucReserve[3]; /* 保留*/
    ConfigInfo_t *ptConfigInfo; /* 指向扫描数据区中的起始地址 */
    uint8_t ucEIPModuleIndex;
}ConfigGroup_t;

typedef struct
{
    uint8_t ucSlaveModelLength;                           /* 产品型号长度 */
    uint8_t ucSlaveMode[MAX_SLAVE_MODEL_NAME_LENGTH];     /*产品型号*/
    uint8_t ucSlaveIDlLength;                           /* 产品ID长度 */
    uint8_t ucSlaveID[MAX_SLAVE_MODEL_NAME_LENGTH];     /*产品ID*/
    ConfigGroup_t  tConfigData;                            /*配置信息*/       
} SlaveConfigControl_t;

typedef struct
{
    uint32_t usSlaveModuleIdent;     /*产品型号Ident*/
    uint32_t uiMoudleIndexUpdataFlag;
    uint8_t ucSlaveStationNum; /* 站号*/
    uint8_t ucSlaveConfigCount; /* 站号*/
    uint8_t ucConfigUpdataFlag; /* 更新标记*/
    uint8_t ucReserve1[1]; /* 保留 */
    uint8_t *pucConfigDataStartAddr; /*存储配置信息的空间*/
} SlaveConfigType_t;

typedef enum
{
  E_FILTER_TIME_1MS,
  E_FILTER_TIME_2MS,
  E_FILTER_TIME_3MS,
  E_FILTER_TIME_4MS,
  E_FILTER_TIME_5MS,
  E_FILTER_TIME_6MS,
  E_FILTER_TIME_7MS,
  E_FILTER_TIME_8MS,
  E_FILTER_TIME_9MS,
  E_FILTER_TIME_10MS
}filter_time_e;

typedef enum
{
  E_FILTER_LEVEL_0,
  E_FILTER_LEVEL_1,
  E_FILTER_LEVEL_2,
  E_FILTER_LEVEL_3,
  E_FILTER_LEVEL_4,
  E_FILTER_LEVEL_5,
  E_FILTER_LEVEL_6
}filter_level_e;

typedef enum
{
  E_CURRENT_RANGE_0,  /*disable */
  E_CURRENT_RANGE_1,  /*0-20mA*/
  E_CURRENT_RANGE_2   /*4-20mA*/
}curr_mst_ran_e;

typedef enum
{
  E_VOL_RANGE_0,   /*disable*/
  E_VOL_RANGE_1,   /*0-10V*/
  E_VOL_RANGE_2,   /*-10-10V*/
  E_VOL_RANGE_3,   /*0-5V*/
  E_VOL_RANGE_4    /*-5-5V*/
}vol_mst_ran_e;

typedef enum
{
  E_VOL_CUR_RANGE_0,   /*disable*/
  E_VOL_CUR_RANGE_1,   /*0-10V*/
  E_VOL_CUR_RANGE_2,   /*-10-10V*/
  E_VOL_CUR_RANGE_3,   /*0-5V*/
  E_VOL_CUR_RANGE_4,    /*-5-5V*/
  E_VOL_CUR_RANGE_5,    /*0-20MA*/
  E_VOL_CUR_RANGE_6     /*4-20MA*/
}vol_curr_mst_ran_e;


typedef struct 
{
    uint8_t   filter_time;   /*滤波时间*/
    uint8_t  filter_level; /*滤波等级*/
    uint8_t  curr_mesurement_range;  /*电流范围*/
    uint8_t  vol_mesurement_range;   /*电压范围 */
    uint8_t  vol_curr_mesurement_range; /*电压电流范围*/   
}mod_config_info_t;

typedef enum
{
  E_CONFIG_TYPE_DIGITAL=1,   /*数字量模块配置*/
  E_CONFIG_TYPE_ANALOG,    /*模拟模块配置*/
  E_CONFIG_TYPE_ENCODER,   /*编码器模块配置*/
  E_CONFIG_TYPE_MODBUSRTU,  /*RTU模块配置*/
  E_CONFIG_TYPE_NOMARL,
  E_CONFIG_TYPE_ERR
}mod_config_type_e;

/* SYS LED闪烁方式控制参数 */
typedef struct
{
    OS_TICK *puiOsLastTime;        /*上一次获取的时间*/
    uint8_t *pucLastLedStatus;     /*上一次灯状态*/
    uint16_t usTimeInterval;       /*闪烁时间间隔*/
    uint8_t  ucLedFlickerCount;      /* 灯闪烁次数 */
    uint8_t ucMAXLedFlickerCount;     /* 最大灯闪烁次数*/
}SystemLEDFlickerModeControl_t;

/******************************************************************
*                           全局变量声明                          *
******************************************************************/

/******************************************************************
*                         全局函数声明                            *
******************************************************************/
void GateWaySelfManager(void *pSelfManagerArgIn);
void ScanPLCManager(void *pScanArgIn);
void ScanSlaveStationManager(void *pScanArgIn);
GW_InterfaceResult_e QueryScanStrategy(ScanStrategy_e *peScanStrategyOut);
GW_InterfaceResult_e EnterCriticalRegion(OS_MUTEX *pmRegionMutex);
GW_InterfaceResult_e ExitCriticalRegion(OS_MUTEX *pmRegionMutex);
void GateWayInitStatusDynamicDiagnosisDataHandle( GW_InterfaceResult_e eInitStatus );
void GetOneProductDiagnosisValue(uint8_t pucaProductInfoIn[], uint8_t ucProductInfoLengthIn, 
                                                        uint8_t ucDiagnosisIDIn, AnalogQuantity_t *ptDiagnosisValueOut);
uint32_t CalculateTheTimeDifference(uint32_t uiCurrentTime, uint32_t uiOldTime);
void CheckLinkAndControl(void);

void ScanPLCManagerSlaveStation();

#endif


