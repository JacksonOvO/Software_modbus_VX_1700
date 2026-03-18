/******************************************************************
*版权所有 (C)2012, 南京埃润技术技术有限公司
*
*文件名称:  ConfigInteractive.h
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

#ifndef _CONFIG_INTERACTIVE_H
#define  _CONFIG_INTERACTIVE_H


/******************************************************************
*                             头文件                              *
******************************************************************/
#include "ComTypes.h"

#include <stdint.h>
/******************************************************************
*                            常量                                 *
******************************************************************/

/******************************************************************
*                           宏定义                                *
******************************************************************/
/*配置文件下载类型*/
#define TRY_DOWNLOAD          (0x01)  /*尝试下载类型*/
#define FORCE_DOWNLOAD        (0x02)  /*强制下载类型*/

#define NO_SOFT_RESET         (0x01)  /*不需要软复位*/

/*升级对象*/
#define UPGRADE_SLAVE         (0)  /*从站升级*/
#define UPGRADE_GW             (1)  /*网关升级*/

/*升级类型*/
#define UPGRADE_TYPE_PROGRAM        (0) /*程序升级*/
#define UPGRADE_TYPE_DEVICEINFO     (1)  /*设备描述文件升级*/
#define UPGRADE_TYPE_MISCELLANEOUS  (2)/*杂项数据改写*/

/*请求或响应的处理结果*/
#define HANDLE_SUCCESS        (0x01)  /*处理结果成功*/
#define HANDLE_FAILED         (0x02)  /*网关处于运行状态，暂不接受组态请求*/
#define CONFIGNUM_DISMATCH    (0X02)  /*配置文件编号不匹配*/
#define TRACETYPE_ERROR       (0X03)  /*跟踪的数据类型错误*/

/*数据修改失败响应的处理结果*/
#define PLC_ONLINE                (0x02) /*PLC在线，禁止修改*/
#define SLAVE_TOPOINDEX_ILLEGAL  (0X03) /*从站拓扑顺序非法*/
#define DATA_ID_NONEXIST          (0x04) /*数据ID不存在*/
#define DATA_LENGTH_ILLEGAL      (0x05) /*数据长度非法*/

/*系统升级响应的处理结果*/
#define SYSTEM_UPGRADE_REQ_HANDLE_SUCCESS    (0x00) /*系统升级请求受理成功*/
#define PRODUCT_BATCH_ERROR                    (0x01) /*生产批次错误*/
#define SERIAL_NUM_ERROR                       (0X02) /*序列号错误*/
#define SLAVE_COUNT_ERROR                      (0x03) /*从站个数错误*/
#define UPGRADE_TYPE_ERROR                     (0x04) /*升级类型错误*/
#define UPGRADE_PACKAGE_SN_ERROR               (0x05) /*升级包序号错误*/          
#define UPGRADE_PACKAGE_LENGTH_ERROR          (0x06) /*升级包长度错误*/ 
#define FLASH_WRITE_FAILED                     (0x07) /*FLASH写入失败*/
#define UPGRADE_PACKAGE_TYPE_ERROR              (0x08) /*升级包类型错误*/
#define UPGRADE_PACKAGE_HARDWARE_VERSION_ERROR  (0x09) /*升级包支持的硬件版本号错误*/
#define PACKAGE_RESEND_MARK_ERROR             (0x0a) /*升级包重传标记错误*/
#define FLASH_ERASE_ERROR                      (0x10) /*FLASH擦除失败*/
#define UPGRADE_TARGET_ERROR                    (0x50) /*升级对象类型错误*/
#define SLAVE_TOPOINDEX_ERROR                   (0x51) /*从站拓扑顺序错误*/
#define SEND_REQUEST_TO_SLAVE_ERROR            (0x60) /*向从站发送请求失败*/
#define RECEIVE_RESPONSE_FROM_SLAVE_ERROR     (0x61) /*接收从站响应失败*/
#define UNKNOWN_ERROR             (0X99) /*未知错误*/

/*消息跟踪类型*/
#define STOP_MSGTRACE             (0x02) /*停止消息跟踪*/

/*代码升级过的标志*/
#define CODE_UPGRADE_MARK             (1) 
/*升级包不是重传包*/
#define PACKET_NO_RESEND_MARK             (0) 
/*升级包是重传包*/
#define PACKET_RESEND_MARK             (1) 

/*16位*/
#define BIT_16             (16) 

/*消息中各内容的位置*/
#define MSGID_LOCATION                  (0)  /*消息ID位于第0位*/
#define MSG_CONTENT_LENGTH_LOCATION   (1)  /*消息内容长度位于第1位*/
#define HANDLE_RESULT_LOCATION         (0)  /*处理结果位于消息内容的第0位*/
#define DOWNLOAD_TYPE_LOCATION         (0)  /*下载类型位于消息内容的第0位*/
#define SLAVE_COUNT_LOCATION           (1)  /*从站个数位于消息内容的第1位*/
#define TRACE_TYPE_LOCATION            (0)  /*数据跟踪类型位于消息内容的第0位*/
#define CONFIGNUM_LOCATION              (1)  /*配置文件编号位于消息内容的第1位*/
#define LOG_LEVEL_LOCATION              (0)  /*日志级别位于消息内容的第0位*/
#define SLAVE_TOPOINDEX_LOCATION       (0)  /*从站拓扑顺序位于消息内容的第0位*/             
#define DATA_ID_LOCATION                (1)  /*数据ID位于每个数据的第1位*/
#define COMMAND_TYPE_LOCATION          (0)  /*消息类型位于消息内容的第0位*/
#define SYSTEM_SLAVE_COUNT_LOCATION    (4)  /*系统升级请求中系统从站个数位于消息内容的第4位*/
#define UPGRADE_TYPE_HANDLE_RESULT_LOCATION    (4)   /*从站升级类型指示响应帧中的处理结果位于消息内容的第4位*/
#define UPGRADE_CONTENT_HANDLE_RESULT_LOCATION (8)   /*从站升级内容指示响应帧中的处理结果位于消息内容的第8位*/
#define UPGRADE_COMPLETE_HANDLE_RESULT_LOCATION (3)  /*从站升级类型指示响应帧中的处理结果位于消息内容的第3位*/
#define UPGRADE_TYPE_LOCATION           (2) /*从站升级请求帧中的升级类型位于消息内容的第2位*/
#define PRODUCT_BATCH_LOCATION           (2) /*从站升级结束请求帧中生产批次位于消息内容的第2位*/

/*消息中各内容的长度*/
#define MAX_MSGID                     (0X8a)  /*最大的消息ID*/
#define MAX_DATA_ID                   (255)   /*数据ID的最大值*/
#define MAX_DATA_LENGTH               (255)   /*数据长度的最大值*/
#define BYTE_SIZE                      (8)    /*一字节占8位*/
#define ONE_BYTE                       (1)    /*一字节*/
#define TO_NEXT_SN                     (1)    /*到下一个序列号*/
#define END_MARK_LENGTH               (1)    /*结束符占1字节*/
#define DOWNLOAD_TYPE_LENGTH          (1)    /*请求下载类型占1字节*/
#define MSG_CONTENT_LENGTH            (2)    /*消息内容长度占2字节*/
#define MSG_HEADER_LENGTH             (8)    /*消息头占8字节*/
#define HANDLE_RESULT_LENGTH          (1)    /*处理结果占1字节*/
#define SLAVE_COUNT_LENGTH            (1)    /*从站个数占1字节*/
#define RESERVE_LENGTH3                (3)   /*保留三个字节，方便扩展*/
#define RESERVE_LENGTH2                (2)   /*保留两个字节，方便扩展*/
#define RESERVE_LENGTH4                (4)   /*保留四个字节，方便扩展*/
#define CONFIGFILE_NUM_LENGTH         (16)  /*配置文件编号占16个字节*/ 
#define GW_SLAVE_MSG_LENGTH           (500)  /*接口调用者指定的网关或从站接收数据缓存空间大小*/
#define CONFIG_ADDR_LENGTH             (4)   /*组态软件地址占4个字节*/
#define CONFIG_PORT_LENGTH             (2)   /*组态软件端口号占2个字节*/
#define COMMAND_TYPE_LENGTH            (1)    /*命令类型占1字节*/
#define UPGRADE_TARGET_LENGTH          (1)   /*升级对象类型占1字节*/
#define UPGRADE_TYPE_LENGTH            (1)   /*升级类型占1字节*/
#define FRAME_TYPE_LENGTH              (1)   /*帧类型长度占1字节*/
#define PRODUCT_BATCH_LENGTH           (4)   /*生产批次长度*/
#define SERIAL_NUM_LENGTH               (4)  /*序列号长度*/
#define UPGRADE_REQ_CONTENT_LEN        (8)   /*系统升级请求内容长度*/
#define UPGRADE_PACKAGE_SN_SIZE        (4) /*升级包序列号的长度为4*/
#define UPGRADE_PACKAGE_LENGTH_SIZE    (2) /*升级包长度的长度为2*/
#define UPGRADE_PACKAGE_COUNT_SIZE     (4) /*升级包总数的长度为4*/
#define UPGRADE_PACKAGE_TYPE_SIZE      (1) /*升级包类型的长度为1*/
#define UPGRADE_REQ_FRAME_SIZE         (160) /*升级请求帧的长度为160*/
#define UPGRADE_TYPE_INDICATE_RESP_FRAME_SIZE (5) /*升级类型指示响应帧的长度为5*/
#define UPGRADE_CONTENT_RESP_FRAME_SIZE (9) /*升级内容响应帧的长度为9*/
#define UPGRADE_COMPLETE_RESP_FRAME_SIZE (4) /*升级结束响应帧的长度为4*/
#define SLAVE_STATION_ID_SIZE              (1) /*从站站号的长度为1*/
#define UPGRADE_PACKAGE_CONTENT_SIZE      (128) /*从站升级包内容长度为128*/
#define HARDWARE_VERSION_NUM_SIZE          (4) /*硬件版本号的长度为4字节*/     
#define GW_UPGRADE_PACKAGE_SIZE          (256) /*网关升级包大小为256字节*/
#define HARDWARE_VERSION_COUNT_SIZE      (1) /*升级包支持的硬件版本个数*/
#define PACKAGE_RESEND_MARK_SIZE        (1) /*升级包重传标志占一个字节*/

/*消息ID*/
#define CONFIGFILE_DOWNLOAD_REQ_ID           (0x00)  /*配置文件下载请求*/
#define CONFIGFILE_DOWNLOAD_RESP_ID          (0x01)  /*配置文件下载请求的响应*/
#define CONFIGFILENUM_DOWNLOAD_REQ_ID        (0x02)  /*请求需要下载的配置文件编号*/
#define CONFIGFILENUM_DOWNLOAD_RESP_ID       (0x03)  /*响应需要下载的配置文件编号*/
#define GWCONFIGFILE_DOWNLOAD_REQ_ID         (0x04)  /*请求需要下载的网关信息*/
#define GWCONFIGFILE_DOWNLOAD_RESP_ID        (0x05)  /*响应需要下载的网关信息*/
#define SLAVECOUNT_DOWNLOAD_REQ_ID           (0x06)  /*请求需要下载的从站个数*/
#define SLAVECOUNT_DOWNLOAD_RESP_ID          (0x07)  /*响应需要下载的从站个数*/
#define SLAVECONFIGFILE_DOWNLOAD_REQ_ID      (0x08)  /*请求需要下载的从站信息*/
#define SLAVECONFIGFILE_DOWNLOAD_RESP_ID     (0x09)  /*响应需要下载的从站信息*/
#define CONFIG_RESULT_REQ_ID                  (0x0A)  /*组态结果发送请求*/
#define CONFIG_RESULT_RESP_ID                 (0x0B)  /*组态结果发送响应*/

#define CONFIGFILE_READ_REQ_ID               (0x10)  /*读取配置文件请求*/
#define CONFIGFILE_READ_RESP_ID              (0x11)  /*读取配置文件响应*/
#define CONFIGFILENUM_SEND_REQ_ID            (0x12)  /*配置文件编号发送*/
#define CONFIGFILENUM_SEND_RESP_ID           (0x13)  /*配置文件编号响应*/
#define GWCONFIGFILE_SEND_REQ_ID             (0x14)  /*网关信息发送*/
#define GWCONFIGFILE_SEND_RESP_ID            (0x15)  /*网关信息响应*/
#define SLAVESTATION_COUNT_REQ_ID            (0x16)  /*从站个数发送*/
#define SLAVESTATION_COUNT_RESP_ID           (0x17)  /*从站个数响应*/
#define SLAVECONFIGFILE_SEND_REQ_ID          (0x18)  /*从站信息发送*/
#define SLAVECONFIGFILE_SEND_RESP_ID         (0x19)  /*从站信息响应*/

#define MESSAGETRACE_REQ_ID                  (0x20)  /*消息跟踪请求*/
#define MESSAGE_TRACE_RESP_ID                (0x21)  /*消息跟踪响应*/
#define SLAVEDATA_SEND_REQ_ID                (0x22)  /*从站数据发送请求*/
#define SLAVEDATA_SEND_RESP_ID               (0x23)  /*从站数据发送响应*/
#define GWDATA_SEND_REQ_ID                   (0x24)  /*网关数据发送请求*/
#define GWDATA_SEND_RESP_ID                  (0x25)  /*网关数据发送响应*/

#define SETLOGLEVEL_REQ_ID                   (0x30)  /*日志级别设置请求*/
#define SETLOGLEVEL_RESP_ID                  (0x31)  /*日志级别设置响应*/
#define CONFIGURATOR_ADDR_REQ_ID            (0x32)  /*组态软件地址请求*/
#define CONFIGURATOR_ADDR_RESP_ID           (0x33)  /*组态软件地址响应*/

#define MODIFY_REQ_ID                         (0x40)  /*数据修改请求*/
#define MODIFY_RESP_ID                        (0x41)  /*数据修改响应*/

#define CONFIGURATOR_SCAN_REQ_ID              (0x50)  /*组态软件扫描请求*/
#define CONFIGURATOR_SCAN_RESP_ID             (0x51)  /*组态软件扫描响应*/
#define GW_DEVICEINFO_SEND_REQ_ID             (0x52)  /*网关设备描述文件基本信息发送请求*/
#define GW_DEVICEINFO_SEND_RESP_ID            (0x53)  /*网关设备描述文件基本信息发送响应*/
#define SLAVESTATION_COUNT_SEND_REQ_ID        (0x54)  /*从站个数发送请求*/
#define SLAVESTATION_COUNT_SEND_RESP_ID       (0x55)  /*从站个数发送响应*/
#define SLAVE_DEVICEINFO_SEND_REQ_ID          (0x56)  /*从站设备描述文件基本信息发送请求*/
#define SLAVE_DEVICEINFO_SEND_RESP_ID         (0x57)  /*从站设备描述文件基本信息发送响应*/

#define COMMAND_REQ_ID                       (0x60)  /*命令请求*/
#define COMMAND_RESP_ID                      (0x61)  /*命令响应*/

#define BLACKBOX_GET_REQ_ID                 (0x70)  /*网关黑匣子信息获取请求*/  
#define BLACKBOX_GET_RESP_ID                (0x71)  /*网关黑匣子信息获取响应*/

#define SYSTEM_UPGRADE_REQ_ID                    (0x80)  /*系统升级请求*/    
#define SYSTEM_UPGRADE_RESP_ID                   (0x81)  /*系统升级响应*/    
#define UPGRADE_TARGET_INDICATE_REQ_ID          (0x82)  /*升级对象指示请求*/    
#define UPGRADE_TARGET_INDICATE_RESP_ID        (0x83)  /*升级对象指示响应*/    
#define UPGRADE_TYPE_INDICATE_REQ_ID            (0x84)  /*升级类型请求*/    
#define UPGRADE_TYPE_INDICATE_RESP_ID          (0x85)  /*升级类型响应*/    
#define UPGRADE_CONTENT_REQ_ID                   (0x86)  /*升级内容请求*/    
#define UPGRADE_CONTENT_RESP_ID                  (0x87)  /*升级内容响应*/    
#define UPGRADE_COMPLETE_REQ_ID                  (0x88)  /*升级结束请求*/    
#define UPGRADE_COMPLETE_RESP_ID                 (0x89)  /*升级结束响应*/ 

#if GW_CONFIGURATION_COMMUNICATION_METHOD == GW_CONFIGURATION_COMMUNICATION_ETHERCAR
#define CFG_ETHERCAT_SNED_WAITING_DELAY (5) /* 单位毫秒*/
#define CFG_ETHERCAT_RECIEVE_OVER_TIME (2000) /* 单位毫秒*/
#define CFG_ETHERCAT_SEND_OVER_TIME (2000) /* 单位毫秒*/
#endif

/******************************************************************
*                           数据类型                              *
******************************************************************/


/*跟踪数据类型*/
typedef enum  
{
    E_TRACEDATA_TYPE_BUSSINESS = 1,   /*业务数据*/
    E_TRACEDATA_TYPE_WARNING,         /*告警数据*/
    E_TRACEDATA_TYPE_DIAGNOSIS,       /*诊断信息*/
    E_TRACEDATA_TYPE_BUSI_WARN,       /*业务数据+告警数据*/
    E_TRACEDATA_TYPE_BUSI_DIAG,       /*业务数据+诊断信息*/
    E_TRACEDATA_TYPE_WARN_DIAG,       /*告警数据+诊断信息*/
    E_TRACEDATA_TYPE_BUSI_WARN_DIAG,  /*业务数据+告警数据+诊断信息*/
    E_TRACEDATA_TYPE_BUTT
}TraceDataType_e;

/*帧类型*/
typedef enum  
{
    E_FRAME_TYPE_UPGRADE_INDICATE = 1,   /*升级类型指示帧*/
    E_FRAME_TYPE_UPGRADE_CONTENT,        /*升级内容帧*/
    E_FRAME_TYPE_UPGRADE_COMPLETE,       /*升级结束帧*/
    E_FRAME_TYPE_UPGRADE_BUTT
}UpgradeFrameType_e;


/*升级包类型*/
typedef enum  
{
    E_UPGRADE_PACKAGE_TYPE_GW = 0,   /*网关升级包*/
    E_UPGRADE_PACKAGE_TYPE_DI,       /*DI升级包*/
    E_UPGRADE_PACKAGE_TYPE_DO,       /*DO升级包*/
    E_UPGRADE_PACKAGE_TYPE_AI,       /*AI升级包*/
    E_UPGRADE_PACKAGE_TYPE_AO,       /*AO升级包*/
    E_UPGRADE_PACKAGE_TYPE_BUTT
}UpgradePackageType_e;

#if GW_CONFIGURATION_COMMUNICATION_METHOD == GW_CONFIGURATION_COMMUNICATION_ETHERCAR
/*消息类型定义*/
typedef enum  
{
    E_CONFIGINTER_MSG_HEAD = 0,   /*组态交互消息头*/
    E_CONFIGINTER_MSG_CONTENT,   /*组态交互消息内容*/
    E_CONFIGINTER_MSG,   /*组态交互消息整体*/
    E_CONFIGINTER_MSG_BUTT
}CONFIGINTER_MSG_e;
/*真假定义*/
typedef enum  
{
    E_TRUE_LOGIC = 1,  /*真*/
    E_FALSE_LOGIC,  /*假*/
    E_LOGIC_BUTT
}LOGIC_e;

/* 数据发送状态定义*/
typedef enum
{
    E_ETHERCAT_SEND_STATUS_NONE = 0, /* 初始态*/
    E_ETHERCAT_SEND_STATUS_SENDING, /* 发送中*/
    E_ETHERCAT_SEND_STATUS_COMPLETE, /* 发送完成*/
    E_ETHERCAT_SEND_STATUS_BUTT
} EtherCATCfgSendStatus_e;

/*组态交互SDO传输结构体定义*/
typedef struct
{
    LOGIC_e eCfgUpDataWriteFlag;/*SDO上行数据写入指示*/
    LOGIC_e eCfgUpDataUpdateFlag;/*SDO上行更新标记*/
    EtherCATCfgSendStatus_e eSendStatus; /* 数据发送状态*/
    uint8_t *pucCfgUpDataWriteBuff;/*上行数据写 入地址*/
    uint16_t usCfgUpDataWriteLen;/*长度*/
    uint8_t  ucReserve[2];
}ConfiguratorDataSDOWrire_t;
#endif

#pragma pack(push, 1)


/* 从组态软件接收到的数据 */
typedef struct
{
    uint8_t ucMsgID;                 /* 接口调用者指定的消息ID */
    uint16_t usRecvDataLength;    /* 接口调用者指定的需要接收的数据大小*/
    uint8_t ucHandleResult;          /* 处理结果 */
    uint16_t usRealRecieveLength;    /* 实际的接收长度 */
    uint8_t *pucRecvtBuff;         /* 接口调用者指定的消息内容缓存空间 */
    uint8_t *pucMsgHeadBuff;      /* 接口调用者指定的消息头缓存空间 */
    int32_t *piRecvFd;             /* 接收组态软件数据使用的句柄*/
} FromConfiguratorData_t;


/* 发送到组态软件的数据 */
typedef struct
{
    uint8_t ucMsgId;                 /* 消息ID，接口调用者指定 */
    uint16_t usSendBuffLength;      /*  接口调用者指定的消息长度 */
    uint8_t *pucSendBuff;           /* 接口调用者指定的发送到组态软件的BUFF */
    uint8_t *pucMsgHeadBuf;         /* 接口调用者指定的消息头缓存空间 */
    int32_t *piSendFd;
} ToConfiguratorData_t;

/* 从组态软件接收到的消息头*/
typedef struct
{
    uint8_t ucMsgID;                    /* 消息ID*/
    uint16_t usMsgContentLength;       /* 消息内容长度*/
    uint8_t ucReserve[5]; /* 保留5个字节*/
} MsgHead_t;

#pragma pack(pop)


/******************************************************************
*                           全局变量声明                          *
******************************************************************/

/******************************************************************
*                         全局函数声明                            *
******************************************************************/
extern void ConfiguratorInteractiveManager (void *pInteractiveManagerArgIn);
#ifdef CONFIGURATOR_MESSAGE_TRACE_TASK
extern void ConfiguratorMessageTraceManager(void *pMessageTraceManagerArgIn);
#endif
#endif


