/******************************************************************
*版权所有 (C)2012, 南京埃润技术技术有限公司
*
*文件名称:  ComTypes.h
*文件标识:
*内容摘要:定义了网关各个模块使用的公用数据类型
*其它说明:
*当前版本:
*作    者: 
*完成日期:  2012/10/11
*
*修改记录1:
*    修改日期:
*    版 本 号:
*    修 改 人:
*    修改内容:
******************************************************************/

#ifndef _COM_TYPES_H
#define  _COM_TYPES_H

/******************************************************************
*                             头文件                              *
******************************************************************/
#include <stdint.h> 
#include <string.h>

/******************************************************************
*                            常量                                 *
******************************************************************/

/******************************************************************
*                           宏定义                                *
******************************************************************/
/* 配置文件编号最大长度 */
#define MAX_CONFIGFILE_NUMBER_LENGTH (16)
/* 最大从站个数 */
#define MAX_SLAVE_STATION_COUNT (32)  
/* 网关MAC地址长度 */
#define MAX_MAC_ADDR_LENGTH (6)
/* 网关IP地址长度 */
#define MAX_IP_ADDR_LENGTH (4)
/* 任务优先级定义 */
#define TASK_PRIORITY_PLC_MANAGER (10) /* 扫描任务：PLC交互优先级 */
#define TASK_PRIORITY_SLAVE_STATION_MANAGER (10) /* 扫描任务：从站交互优先级 */
#define TASK_PRIORITY_GATEWAY_SELF (10) /* 网关自处理任务（网关的告警以及诊断信息）*/
#define TASK_PRIORITY_CONFIGURATOR (17) /* 组态管理任务优先级 */
#ifdef CONFIGURATOR_MESSAGE_TRACE_TASK
#define TASK_PRIORITY_CONFIGURATOR_MESSAGE_TRACE 28 /* 组态消息跟踪管理任务优先级 */
#endif
/* 任务栈大小定义（协议栈的任务栈大小，按照协议栈的功能设计书进行设置） */
#define TASK_STACK_SIZE_PLC_MANAGER (512) /* PLC交互任务 */
#define TASK_STACK_SIZE_SLAVE_STATION_MANAGER (512) /* 从站交互任务 */
#define TASK_STACK_SIZE_GATEWAY_SELF (512) /* 网关自处理任务 */
#define TASK_STACK_SIZE_CONFIGURATOR_INTERACTIVE (512) /* 组态管理交互任务 */
#ifdef CONFIGURATOR_MESSAGE_TRACE_TASK
#define TASK_STACK_SIZE_CONFIGURATOR_MESSAGE_TRACE 512 /* 组态消息跟踪管理任务 */
#endif
#define TASK_PARAMETERS_FIRST_EXECUTE (0) /*任务函数第一次执行所使用的参数*/
#define TASK_STACK_SAFE       (10) /*任务堆栈安全保护*/
#define TASK_MESSAGES_NUM_MAX (0) /*任务消息队列消息数目最大值*/
#define TASK_ROUND_TIMR_SLICE (0) /*任务循环时间片大小，多个任务具有相同优先级时使用*/
#define TASK_TCB_EXTEN         (0) /*任务TCB 扩展*/
/* 网关程序状态定义 */
#define GW_STATE_IDLE (0) /* 空闲态 */
#define GW_STATE_READY (1) /* 就绪态 */
#define GW_STATE_RUN (2) /* 运行态 */
/*删除任务状态定义*/
#define DELETE_SCANSLAVETASK_TAG   ( 1 ) /*准备删除*/
#define DELETE_SCANSLAVETASKCOMPLETED_TAG   ( 2 ) /*删除完成*/

/* BEGIN: Added by , 2012/12/4   PN:采用全局变量的方式，解决组态管理任务与初始化任务之间的冲突 */
/* 定义网关初始化状态*/
#define GW_INIT_NOT_FINISH 0
#define GW_INIT_FINISH 1
/* END:   Added by , 2012/12/4 */
/*函数入参判断宏定义*/
#ifndef NULL_CHECK
#define  NULL_CHECK(FuncPara)  if (NULL == FuncPara) \
                                   { \
                                       return E_GW_ERROR_NULL_PARAMETER; \
                                    } 
#endif

#ifndef NULL_CHECK_NOT_RETURN_VALUE
#define  NULL_CHECK_NOT_RETURN_VALUE(FuncPara)  if (NULL == FuncPara) \
                                   { \
                                       return; \
                                    } 
#endif

/*函数进出日志打印宏定义*/
#ifndef FUNC_ENTER
#define FUNC_ENTER( )   //GwLogOutput(E_GW_LOG_LEVEL_5_INFO, "%s %s %d  Enter\n", __FILE__, __FUNCTION__, __LINE__)
#endif
#ifndef FUNC_EXIT
#define FUNC_EXIT( )   //GwLogOutput(E_GW_LOG_LEVEL_5_INFO, "%s %s %d  Exit\n", __FILE__, __FUNCTION__, __LINE__)
#endif

/* 比特值 定义*/
#define ADAPTER_BIT_OFF_VALUE 0
#define ADAPTER_BIT_ON_VALUE 1

/* 一个字符的比特位个数*/
#define ONE_CHAR_BIT_COUNT (8)

/* 设置字符X的比特位Y为1*/
#define GW_SET_BIT_ON(x,y) ((x)|= (1<<(y))) 
/* 设置字符X的比特位Y为0*/
#define GW_SET_BIT_OFF(x,y) ((x)&= (~(1<<(y))))

/* 获取字符X的比特位Y的值*/
#define GW_GET_BIT_VALUE(x,y) (((x)&= (1<<(y)))>>(y))

/* 扫描过程中，告警数据、诊断信息存在标记*/
#define SCAN_WARN_DATA_NOT_EXIST 0
#define SCAN_WARN_DATA_EXIST 1
#define SCAN_DIAGNOSIS_DATA_NOT_EXIST 0
#define SCAN_DIAGNOSIS_DATA_EXIST 1
/*告警数据产生标记*/
#define WARN_DATA_NOT_PRODUCE 0
#define WARN_DATA_PRODUCE 1


/*适配器EtherCAT宏定义*/
#if ADAPTER_SUPPORT_TYPE == ADAPTER_SUPPORT_ETHERCAT
#define SYSTEM_LED_ADDR ((GPIO_TypeDef *)GPIOB_BASE)
#define SYSTEM_LED_VALUE  (((uint16_t)0x0008)) /*GPIO_PE4管脚*/
#endif
/*err灯*/
#define ERR_LED_ADDR ((GPIO_TypeDef *)GPIOB_BASE)
#define ERR_LED_VALUE  (((uint16_t)0x0080)) /*GPIO_PE0管脚*/

/*link灯*/
#define PORTA_LED_ADDR ((GPIO_TypeDef *)GPIOC_BASE)
#define PORTA_LED_VALUE  (((uint16_t)0x0001)) /*GPIO_PC0管脚*/

#define PORTB_LED_ADDR ((GPIO_TypeDef *)GPIOC_BASE)
#define PORTB_LED_VALUE  (((uint16_t)0x0002)) /*GPIO_PC1管脚*/


/* 运行正常，1hz闪烁 */
#define NORMAL_STATUS_FREQUENCE (5)
#define NARMAL_STATUS_FREQUENCE_2   (10)
/* 部分从站丢失，5hz闪烁 */
#define PRRT_SLAVE_STATION_LOST_FREQUENCE   (1)
#define PRRT_SLAVE_STATION_LOST_FREQUENCE_2   (2)

/* 从站配置失败 */
#define PRRT_SLAVE_STATION_CFGERR_FREQUENCE   (20)
#define PRRT_SLAVE_STATION_CFGERR_FREQUENCE_2   (25)
#define PRRT_SLAVE_STATION_CFGERR_FREQUENCE_3   (30)
#define PRRT_SLAVE_STATION_CFGERR_FREQUENCE_4   (35)
/* 从站扫描失败 */
#define PRRT_SLAVE_STATION_SCANERR_FREQUENCE   (20)
#define PRRT_SLAVE_STATION_SCANERR_FREQUENCE_2   (25)

/* 从站交互失败重传 */
#define RETRANSMIT_COUNT    (5)        /* 重传次数 */
#define RETRANSMIT_INTERVAL (1)         /* 重传间隔，单位为秒 */

/* PLC连接状态定义 */
#define PLC_LINK_STATUS_CONNECT (0)     /* PLC处于连接状态*/
#define PLC_LINK_STATUS_DISCONNECT (1)  /* PLC处于断开状态*/    

/* PLC正常连接时的丢失时间定义*/
#define PLC_DISCONNECT_TIME_NONE (0)

#define  CRC16_VALUE_LENGTH         (2)
#define  UART_DRIVER_CRC16_NOERR    (0)


/******************************************************************
*                           数据类型                              *
******************************************************************/
/* 各个模块接口返回值定义 */
typedef enum
{
    /*共用数据区*/
    E_GW_ERROR_NONE = 0  , /*无错误，正常返回 */
    E_GW_ERROR_NULL_PARAMETER , /*接口的一个或多个入参为空 */
    
    /*初始化部分*/
    E_GW_ERROR_START_OS_INIT = 100, /* OS初始化失败*/
    E_GW_ERROR_START_CREATE_START_TASK, /* 创建开始任务失败*/
    E_GW_ERROR_START_OS_START, /* 启动OS失败*/
    E_GW_ERROR_GW_STATUS,         /*网关状态非法*/
    E_GW_ERROR_GET_GW_STATION_NUMBER, /* 读取网关站号失败 */
    E_GW_ERROR_GET_GW_MAC_ADDR,  /* 获取MAC地址失败 */
    E_GW_ERROR_GET_GW_IP_ADDR,  /* 获取IP地址失败 */
    E_GW_ERROR_GET_GW_GATE_WAY_ADDR,  /* 获取网关地址失败 */
    E_GW_ERROR_GET_GW_SUB_MASK_ADDR,  /* 获取子网掩码失败 */
    E_GW_ERROR_INIT_ENET_DRIVER,  /* 以太网驱动初始化失败 */
    E_GW_ERROR_INIT_URART_DRIVER,  /* 串口驱动初始化失败 */
    E_GW_ERROR_INIT_IIC_DRIVER,  /* IIC驱动初始化失败 */
    E_GW_ERROR_INIT_MFP3_DRIVER,  /* MFP3驱动初始化失败 */
    E_GW_ERROR_INIT_LWIP_STACK,  /* LWIP协议栈初始化失败 */
    E_GW_ERROR_READ_DIP_SWITCHES,/*读取拨码开关失败*/
    E_GW_ERROR_INIT_MODBUS_485_STACK,  /* Modbus 485(RTU)协议栈初始化失败 */
    E_GW_ERROR_CRREATE_MODBUS_485_ACCESS_MUTEXT,  /* 创建MODBUS 485访问锁失败 */
    E_GW_ERROR_CRREATE_CONFIGURATOR_IP_MUTEXT,  /* 创建组态软件IP地址锁失败 */
    E_GW_ERROR_CRREATE_LOG_SEND_MUTEXT,  /* 创建组日志发送锁失败 */
    E_GW_ERROR_CRREATE_CONFIGURATOR_INTERACTIVE_TASK,  /* 创建组态交互任务失败 */
    E_GW_ERROR_CRREATE_CONFIGURATOR_MESSAGE_TRACE_TASK,  /* 创建组态消息跟踪任务失败 */
    E_GW_ERROR_ALLOC_SLAVE_STATION_NUMBER,  /* 从站站号分配失败 */
    E_GW_ERROR_NONE_ALLOC_SLAVE_TIMEOUT_END,/*所有从站分配完毕,超时结束*/
    E_GW_ERROR_NONE_ALLOC_SLAVE_TERMINAL_RESISTANCE_END,/*所有从站分配完毕,终端电阻结束*/
    E_GW_ERROR_SCAN_DATA_AREA_SHORT,        /*扫描数据区不足*/
    E_GW_ERROR_GW_DEVICE_BUFFER_TOO_SHORT,  /* 网关设备描述文件缓冲区过短 */  
    E_GW_ERROR_READ_FLASH_GW_DEVICE_INFO,  /* 从FLASH中，读取网关设备描述文件失败 */
    E_GW_ERROR_READ_FLASH_GW_INVALID_READ_FLAG,  /* 从FLASH中，读取网关设备描述文件时，读取标志错误 */
    E_GW_ERROR_READ_CONFIG_FILE_NUMBER,  /* 从EEROM或其它介质中，读取配置文件编号失败 */
    E_GW_ERROR_CONFIG_FILE_NUMBER_BUFFER_TOO_SHORT,  /* 配置文件编号缓冲区过短 */
    E_GW_ERROR_READ_GW_CONFIG_INFO,  /* 从EEROM或其它介质中，读取网关信息失败 */
    E_GW_ERROR_READ_GW_CONFIG_INFO_INVALID_READ_FLAG,  /* 读取网关配置信息时，读取标志错误*/
    E_GW_ERROR_GW_CONFIG_BUFFER_TOO_SHORT,  /* 网关配置文件缓冲区过短 */
    E_GW_ERROR_READ_SLAVE_STATION_COUNT,  /* 从EEROM或其它介质中，读取从站个数失败 */
    E_GW_ERROR_READ_SLAVE_CONFIG_INFO,  /* 从EEROM或其它介质中，读取从站信息失败 */
    E_GW_ERROR_SLVAE_CONFIG_BUFFER_TOO_SHORT,  /* 从站配置文件缓冲区过短 */
    E_GW_ERROR_GW_INFO_STATE,         /*网关信息类型非法*/
    E_GW_ERROR_DATA_STATE,            /*数据类型非法*/
    E_GW_ERROR_DIAGNOSIS_GW_BASE_INFO,  /* 网关基本信息非法 */
    E_GW_ERROR_DIAGNOSIS_GW_CONFIG_INFO,  /* 网关配置信息非法 */
    E_GW_ERROR_DIAGNOSIS_GW_WARN_INFO,  /* 网关告警信息非法 */
    E_GW_ERROR_DIAGNOSIS_GW_DIAGNOSIS_INFO,  /* 网关诊断信息非法 */
    E_GW_ERROR_GW_SCAN_AREA_PROTECTION,  /*创建网关数据扫描区数据锁失败*/
    E_GW_ERROR_DOWN_DATA_PROTECTION,  /*创建下行业务数据数据锁失败*/
    E_GW_ERROR_UP_DATA_PROTECTION,  /*创建上行业务数据数据锁失败*/
    E_GW_ERROR_GET_GW_PLC_BAUD,  /*获取网关与PLC 通信波特率失败*/
    E_GW_ERROR_CONFIG_GW_BAUD_RATE,  /* 配置网关与从站之间通信的波特率失败 */
    E_GW_ERROR_CONFIG_GW_OCCUPIED_STATION_COUNT,  /* 配置从站逻辑站数失败 */
    E_GW_ERROR_SLAVE_COUNT,           /*从站个数非法*/
    E_GW_ERROR_SLAVE_TOPOLOGY_INDEX,  /* 从站拓扑顺序错误 */
    E_GW_ERROR_CONFIG_SALVE_STATION,  /* 配置某个从站失败 */
    E_GW_ERROR_GET_SLAVE_INTERACTIVE_INFO,  /* 获取从站数据交互信息失败 */
    E_GW_ERROR_SEND_SLAVE_INDICATE_INFO,         /*发送从站指示信息失败*/
    E_GW_ERROR_CRC16_VALUE,          /*CRC16校验错误*/  
#if (ADAPTER_SUPPORT_TYPE == ADAPTER_SUPPORT_ETHERCAT)
    E_GW_ERROR_ETHERCAT_DICTIONARY_INIT,  /*初始化对象字典失败*/
    E_GW_ERROR_ET1100_DRIVER,/*ET1100驱动初始化失败*/
#endif
    /* 扫描部分 */
    E_GW_ERROR_CRREATE_PLC_INTERACTIVE_TASK = 500,  /* 创建PLC交互任务失败 */
    E_GW_ERROR_CRREATE_SLAVE_STATION_INTERACTIVE_TASK,  /* 创建从站交互任务失败 */
    E_GW_ERROR_CRREATE_GATE_WAY_SELF_TASK,  /* 创建网关自处理任务失败 */
    E_GW_ERROR_QUERY_SCAN_STRATEGY,  /* 查询扫描策略失败 */
    E_GW_ERROR_CCLINK_READ_NONE,  /* MFP3数据区中数据没有刷新，没有读到任何数据*/
    E_GW_ERROR_CCLINK_READ_DIGITAL_DATA,  /* 从MFP3数据区中，读取数字量失败 */
    E_GW_ERROR_CCLINK_READ_ANALOG_DATA,  /* 从MFP3数据区中，读取模拟量失败 */
    E_GW_ERROR_CCLINK_WRITE_NONE,  /* MFP3驱动不充许写，没有写入任何内容*/
    E_GW_ERROR_WRITE_DIGITAL_DATA,  /* 写入数字量失败 */
    E_GW_ERROR_WRITE_ANALOG_DATA,  /* 从MFP3数据区中，写入模拟量失败 */
    E_GW_ERROR_SEND_DOWN_DATA_TO_SLAVE ,  /* 向从站发送下行数据失败 */
    E_GW_ERROR_RECIEVE_UP_DATA_FROM_SALVE,  /* 获取上行数据失败 */
    E_GW_ERROR_ENTER_CRITICAL_REGION,  /* 进入临界区失败 */
    E_GW_ERROR_EXIT_CRITICAL_REGION,  /* 退出临界区失败 */
    E_GW_ERROR_DELETE_PLC_MANAGER_TASK,  /* 删除PLC管理任务失败*/
    E_GW_ERROR_DELETE_SLAVE_MANAGER_TASK,  /* 删除从站管理任务失败*/
    E_GW_ERROR_DELETE_GW_SELF_MANAGER_TASK,  /* 删除网关自处理任务失败*/
    E_GW_ERROR_DELETE_CONFIGURATOR_INTERACTIVE_TASK,  /* 删除组态交互任务失败*/
    E_GW_ERROR_DELETE_CONFIGURATOR_MESSAGE_TRACE_TASK,  /* 删除组态消息跟踪任务失败*/
    E_GW_ERROR_GET_PLC_STATUS,  /* 获取PLC状态失败 */
    E_GW_ERROR_GET_SALVE_DEVICE_COMMUNICATION,  /* 通信失败 */
    E_GW_ERROR_GET_SALVE_DEVICE_BUFFER_TOO_SHORT, /* 存储从站设备描述文件的缓冲区过短*/
    E_GW_ERROR_BIT_LOCATION, /* BIT位置错误 */
    E_GW_ERROR_INVALID_SCAN_DATA_TYPE, /* 扫描数据类型非法*/
    E_GW_ERROR_DOWN_DIGITAL_DATA_NOT_EXIST, /* 下行数字量不存在*/
    E_GW_ERROR_DOWN_ANALOG_DATA_NOT_EXIST, /* 下行模拟量不存在*/
    E_GW_ERROR_UP_DIGITAL_DATA_NOT_EXIST, /* 上行数字量不存在*/
    E_GW_ERROR_UP_ANALOG_DATA_NOT_EXIST, /* 上行模拟量不存在*/
    E_GW_ERROR_DOWN_DIGITAL_DATA_TOO_MORE, /* 下行数字量过多*/
    E_GW_ERROR_DOWN_ANALOG_DATA_TOO_MORE, /* 下行模拟量过多*/
    E_GW_ERROR_UP_DIGITAL_DATA_TOO_MORE, /* 上行数字量过多*/
    E_GW_ERROR_UP_ANALOG_DATA_TOO_MORE, /* 上行模拟量过多*/
    E_GW_ERROR_BASE_INFO_MANUFACTURER_ID_INVALID,  /*厂商ID非法*/

    /* 组态交互部分 */
    E_GW_ERROR_WRITE_CONFIG_FILE_NUMBER = 1000,  /* 向EEROM或其它介质中，写入配置文件编号失败 */
    E_GW_ERROR_WRITE_GW_CONFIG_FILE,  /* 向EEROM或其它介质中，写入配置文件（网关部分）失败 */
    E_GW_ERROR_WRITE_SLAVE_STATION_COUNT,  /* 将从站个数写入EEROM或其它介质中失败 */
    E_GW_ERROR_WRITE_SLAVE_CONFIG_FILE,  /* 向EEROM或其它介质中写入配置文件（从站部分）失败 */
    E_GW_ERROR_SEND_TO_CONFIGURATOR,  /* 发送数据到组态软件失败 */
    E_GW_ERROR_NORMAL_CONNECTION_INVALID,  /* 普通连接断开或无效 */
    E_GW_ERROR_RECIEVE_FROM_CONFIGURATOR,  /* 从组态软件接收数据失败 */
    E_GW_ERROR_CREATE_INTERACTIVE_CONNECTION ,  /*  创建普通连接失败 */
    E_GW_ERROR_CREATE_LOG_CONNECTION,  /*  为LOG日志连接失败 */
    E_GW_ERROR_CREATE_MESSAGE_TRACE_CONNECTION,  /*  消息跟踪连接创建失败 */
    E_GW_ERROR_CREATE_CONNECTION_AS_SERVER,  /*  网关作为服务端，创建连接失败 */
    E_GW_ERROR_CONFIGURATOR_INVALID_IP,  /* 无效的组态IP地址 */
    E_GW_ERROR_CONFIGURATOR_INVALID_PORT,  /* 无效的组态端口号 */
    E_GW_ERROR_CONFIGURATOR_LOG_LEVEL,  /* 日志级别设置失败 */
    E_GW_ERROR_INVALID_MESSAGE_CONTENT, /* 非法、无效消息内容 */
    E_GW_ERROR_INVALID_MESSAGE_ID,  /* 非法、无效消息ID */
    E_GW_ERROR_INVALID_MESSAGE_HEAD,/* 非法、无效消息头*/
    E_GW_ERROR_INVALID_CONNCTION_TYPE,/* 非法的socket连接类型*/
    E_GW_ERROR_GET_GW_PRODUCT_INFO, /* 获取网关产品信息失败 */
    E_GW_ERROR_TOO_SHORT_PRODUCT_INFO_BUFFER, /* 网关产品信息缓冲区过短 */
    E_GW_ERROR_WRITE_FILE_DATA_TOO_LEN, /*写文件数据过长*/
    E_GW_ERROR_SLAVE_STATION_UPGRADE, /*从站升级失败*/
#if (ADAPTER_SUPPORT_TYPE == ADAPTER_SUPPORT_ETHERCAT)
    E_GW_ERROR_ETHERCAT_SEND_CONFIG_TIMEOUT, /*EtherCAT驱动等待信号量超时*/
    E_GW_ERROR_ETHERCAT_SDODATA_READ_WRITE,/*读写SDO数据失败*/
    E_GW_ERROR_ETHERCAT_CONFIG_INVALID_MESSAGE,/*非法的消息类型*/
#endif
#if ( GW_CONFIG_FILE_SAVE_METHOD == GW_CONFIG_FILE_SAVE_FLASH )
    E_GW_ERROR_FLASH_WRITE_TOO_LONG_SOURCE_BUFFER, /*将配置文件写入FLASH时，源BUFFER过长 */
#endif    
    E_GW_ERROR_CYCLIC_DATA_LENGTH_TOO_SHORT,    /*周期性数据区过短*/
    E_GW_ERROR_BUTT
} GW_InterfaceResult_e;

typedef enum
{
    E_MOD_CONFIG_FAILED,
    E_MOD_CONFIG_SUCESSED
}MD_ConfigStatus_e;


    
/* 扫描使用的本地数据类型定义 */
/* 数字量 */
typedef struct
{
    uint8_t data:1; 
    uint8_t reserve:7;
} DigitalValue_t;

/* 模拟量 */
typedef uint16_t AnalogQuantity_t; 
/* 网关状态机名称定义 */
typedef enum
{
    E_GW_STATE_IDEL = 0, /* 空闲态 */
    E_GW_STATE_PLATFORM_READY, /* 平台就绪态：硬件、驱动、协议栈初始化完成，组态管理任务创建成功 */
    E_GW_STATE_BUSINESS_READY, /* 业务就绪态：从站站号分配成功，网关、从站的诊断与配置成功 */
    E_GW_STATE_UPGRADE_READY, /* 升级就绪态：从站不存在，并且PLC也不存在时，进入 */
    E_GW_STATE_NORMAL_RUNNING, /* 运行态：扫描任务创建成功 */
    GW_STATE_BUTT
} GWState_e; 

typedef enum
{
    E_GW_LED_STATUS_OK = 0,    /**/
    E_GW_LED_STATUS_SCAN_SLAVER_ERR, 
    E_GW_LED_STATUS_CONFIG_SLAVER_ERR, 
    E_GW_LED_STATUS_COMPARE_SLAVER_ERR, 
    E_GW_LED_STATUS_DIAGNOSE_MANUFACTURER_ID_ERR, /*诊断从站厂商ID失败*/
    E_GW_LED_STATUS_BOTTOM_BUS_ERR,   /*底部总线错误*/
    E_GW_LED_STATE_BUTT
} GWLedStatus_e; 

/*扫描 数据状态 */
typedef enum
{
    E_SCAN_DATA_STATUS_INIT = 0,  /*初始态，初始化时，设置*/
    E_SCAN_DATA_STATUS_UPDATED, /* 数据更新态 */
    E_SCAN_DATA_STATUS_HOLD, /* 数据保持态 */
    E_SCAN_DATA_STATUS_BUTT
}ScanDataStatus_e;

/* 诊断信息获取标志 */
typedef enum
{
    E_GET_DIAGNOSIS_NO = 0, /* 不需要获取诊断信息 */
    E_GET_DIAGNOSIS_YES, /* 需要获取诊断信息 */
    E_GET_DIAGNOSIS_BUTT
} GetDiagnosis_e;

/* 网关设备描述文件信息种类定义 */
typedef enum
{
    E_GW_DEVICE_INFO_TYPE_ALL = 0, /* 全部信息 */
    E_GW_DEVICE_INFO_TYPE_BASE, /* 基本信息 */
    E_GW_DEVICE_INFO_TYPE_CONFIG, /* 配置信息 */
    E_GW_DEVICE_INFO_TYPE_WARN, /* 告警信息 */
    E_GW_DEVICE_INFO_TYPE_DIAGNOSIS, /* 诊断信息 */
    E_GW_DEVICE_INFO_TYPE_CCLINK, /* CCLINK信息 */
    E_GW_DEVICE_INFO_TYPE_BUTT
}GwDeviceInfoType_e;

/* 从站操作指示 */
typedef enum
{
    E_SLAVE_OPERATION_INSTRUCTION_SOFT_RESET = 0, /* 从站软复位指示 */
    E_SLAVE_OPERATION_INSTRUCTION_UPGRADE, /* 从站升级指示 */
    E_SLAVE_OPERATION_INSTRUCTION_NEXT_ALLOC_PREPARE,  /* 下一个从站站号分配准备指示 */
    E_SLAVE_OPERATION_INSTRUCTION_NEXT_ALLOC_FINISH, /* 下一个从站站号分配结束指示 */
    E_SLAVE_OPERATION_INSTRUCTION_BUTT
}SlaveOperationInstruction_e;

/* 从站产品型号*/
#define MAX_SLAVE_MODEL_NAME_LENGTH (6)
/* 从站ID型号*/
#define MAX_SLAVE_MODEL_ID_LENGTH (2)
typedef struct
{
    uint8_t ucModelLength; /* 产品型号长度*/
    uint8_t ucaModelName[MAX_SLAVE_MODEL_NAME_LENGTH]; /* 产品型号*/
    uint8_t ucIDLength; /* ID长度*/
    uint8_t ucaIDName[MAX_SLAVE_MODEL_ID_LENGTH]; /* ID*/
} SlaveModel_t;

/* 从站基本信息 */
typedef struct
{
uint8_t ucVendorId; /* 厂商ID */
uint8_t ucChannelCount; /* 通道数 */
uint8_t ucProductModel[MAX_SLAVE_MODEL_NAME_LENGTH]; /* 产品型号 */
} SlaveBaseInfo_t;

/******************************************************************
*                           全局变量声明                          *
******************************************************************/
/******************************************************************
*                         全局函数声明                            *
******************************************************************/

#endif


