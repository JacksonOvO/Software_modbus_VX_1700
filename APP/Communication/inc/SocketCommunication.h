/******************************************************************
*版权所有 (C)2012, 南京埃润技术技术有限公司
*
*文件名称:  SocketCommunication.h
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
#ifndef _SOCKET_COMMUNICATION_H_
#define _SOCKET_COMMUNICATION_H_

/******************************************************************
*                             头文件                              *
******************************************************************/
#if GW_CONFIGURATION_COMMUNICATION_METHOD == GW_CONFIGURATION_COMMUNICATION_SOCKET
#include "GWOptions.h"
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
#define PORT_BASE   (9990)  /* 基本的端口号*/
#define PORT_GWLOG  (9991)  /* 网关日志端口号*/
#ifdef CONFIGURATOR_MESSAGE_TRACE_TASK
#define PORT_MESSAGE_TRACE  (9992)  /* 网关日志端口号*/
#endif
#define IP_LEN       (4)    /* IP地址占四个字节 */
#define PORT_LEN     (1)    /* 端口号占一个字节*/

#define NORMAL_TIMEOUT  (2000)  /*普通连接的超时时间为2秒*/
#define LOG_TIMEOUT      (1000)  /* 日志连接的超时时间为1秒*/

#define INVALID_FD       (-1)   /* 无效的句柄 */

/******************************************************************
*                           数据类型                              *
******************************************************************/
/* SOCKET连接类型 */
typedef enum
{
    E_SOCKET_CONNECTION_TYPE_NORMAL = 0, /* 普通连接：用于与组态软件之间的交互 */
    E_SOCKET_CONNECTION_TYPE_LOG, /* 日志连接：用于日志发送 */
#ifdef CONFIGURATOR_MESSAGE_TRACE_TASK    
    E_SOCKET_CONNECTION_TYPE_MESSAGE_TRACE, /* 消息跟踪连接：用于消息跟踪交互 */
#endif    
    E_SOCKET_CONNECTION_TYPE_BUTT
} SocketConnectionType_e;

/******************************************************************
*                           全局变量声明                          *
******************************************************************/
/* 端口9990的Socket连接句柄 */
extern int32_t giNormalFd;

/* 端口9991的Socket连接句柄 */
extern int32_t giLogFd;


#ifdef CONFIGURATOR_MESSAGE_TRACE_TASK
/* 端口9992的Socket连接句柄 */
extern int32_t giMessageTraceFd;    
#endif

/*组态软件IP地址*/
extern uint32_t  uiConfiguratorIP;

#ifdef CONFIGURATOR_MESSAGE_TRACE_TASK
#if GW_SUPPORT_OS == GW_SUPPORT_UCOSIII
extern OS_MUTEX mConfiguratorIPMutex; /* 组态软件IP地址操作锁 */
#endif
#endif

/******************************************************************
*                         全局函数声明                            *
******************************************************************/
GW_InterfaceResult_e SocketConnectionManager (SocketConnectionType_e eConnectionTypeIn);
#endif
#endif
