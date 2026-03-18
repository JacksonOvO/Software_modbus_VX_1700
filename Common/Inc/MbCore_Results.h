/**************************************************************************************
Copyright (c) Hilscher Gesellschaft fuer Systemautomation mbH. All Rights Reserved.
***************************************************************************************
$Id: MbCore_Results.h 74751 2018-03-20 15:31:54Z Alexander.Ivanov $:

Description:
  Result definitions for Modbus Core
**************************************************************************************/

#ifndef __MB_CORE_RESULTS_H
#define __MB_CORE_RESULTS_H

#include<stdint.h>

/////////////////////////////////////////////////////////////////////////////////////
// Modbus Core
/////////////////////////////////////////////////////////////////////////////////////
//
// MessageId: ERR_MB_CORE_INVALID_IP
//
// MessageText:
//
// Invalid IP Address.
//
#define ERR_MB_CORE_INVALID_IP           ((uint32_t)0xC1080001L)

//
// MessageId: ERR_MB_CORE_MODBUS_INVALID_PARAMETERS
//
// MessageText:
//
// The supplied parameters exceed the valid Modbus ranges.
//
#define ERR_MB_CORE_MODBUS_INVALID_PARAMETERS ((uint32_t)0xC1080002L)

//
// MessageId: ERR_MB_CORE_MODBUS_MALFORMED_MESSAGE
//
// MessageText:
//
// A message not following the Modbus format was received.
//
#define ERR_MB_CORE_MODBUS_MALFORMED_MESSAGE ((uint32_t)0xC1080003L)

//
// MessageId: ERR_MB_CORE_MODBUS_ILLEGAL_FUNCTION
//
// MessageText:
//
// A message for unsupported Modbus function code was received.
//
#define ERR_MB_CORE_MODBUS_ILLEGAL_FUNCTION ((uint32_t)0xC1080004L)

//
// MessageId: ERR_MB_CORE_MODBUS_ILLEGAL_DATA_VALUE
//
// MessageText:
//
// A Modbus message with unexpected data size was received.
//
#define ERR_MB_CORE_MODBUS_ILLEGAL_DATA_VALUE ((uint32_t)0xC1080005L)

//
// MessageId: ERR_MB_CORE_MODBUS_UNEXPECTED_RESPONSE
//
// MessageText:
//
// A Modbus response that does not match the last sent request was received.
//
#define ERR_MB_CORE_MODBUS_UNEXPECTED_RESPONSE ((uint32_t)0xC1080006L)

//
// MessageId: ERR_MB_CORE_MODBUS_EXCEPTION
//
// MessageText:
//
// A Modbus exception response was received.
//
#define ERR_MB_CORE_MODBUS_EXCEPTION     ((uint32_t)0xC1080007L)

//
// MessageId: ERR_MB_CORE_MODBUS_INVALID_VALUE
//
// MessageText:
//
// A supplied parameter is not a valid Modbus value.
//
#define ERR_MB_CORE_MODBUS_INVALID_VALUE ((uint32_t)0xC1080008L)

//
// MessageId: ERR_MB_CORE_CM_CALLBACK_NOT_REGISTERED
//
// MessageText:
//
// Callback functions are not registered.
//
#define ERR_MB_CORE_CM_CALLBACK_NOT_REGISTERED ((uint32_t)0xC1080010L)

//
// MessageId: ERR_MB_CORE_CM_NETWORK_PROBLEM
//
// MessageText:
//
// Connection Manager has a network (communication) problem.
//
#define ERR_MB_CORE_CM_NETWORK_PROBLEM   ((uint32_t)0xC1080011L)

//
// MessageId: ERR_MB_CORE_CM_SERVER_INVALID_CONFIGURATION
//
// MessageText:
//
// The supplied configuration for the Server Connection Manager is invalid.
//
#define ERR_MB_CORE_CM_SERVER_INVALID_CONFIGURATION ((uint32_t)0xC1080020L)

//
// MessageId: ERR_MB_CORE_CM_SERVER_ALREADY_STARTED
//
// MessageText:
//
// The Server Connection Manager has already been started.
//
#define ERR_MB_CORE_CM_SERVER_ALREADY_STARTED ((uint32_t)0xC1080021L)

//
// MessageId: ERR_MB_CORE_CM_SERVER_ALREADY_STOPPED
//
// MessageText:
//
// The Server Connection Manager has already been stopped.
//
#define ERR_MB_CORE_CM_SERVER_ALREADY_STOPPED ((uint32_t)0xC1080022L)

//
// MessageId: ERR_MB_CORE_CM_SERVER_TIMEOUT_IDLE
//
// MessageText:
//
// The Server Connection Manager's Idle Timeout has expired.
//
#define ERR_MB_CORE_CM_SERVER_TIMEOUT_IDLE ((uint32_t)0xC1080023L)

//
// MessageId: ERR_MB_CORE_CM_SERVER_NOT_ALLOWED
//
// MessageText:
//
// The action is not allowed for the Server Connection Manager.
//
#define ERR_MB_CORE_CM_SERVER_NOT_ALLOWED ((uint32_t)0xC1080024L)

//
// MessageId: ERR_MB_CORE_CM_CLIENT_INVALID_CONFIGURATION
//
// MessageText:
//
// The supplied configuration for the Client Connection Manager is invalid.
//
#define ERR_MB_CORE_CM_CLIENT_INVALID_CONFIGURATION ((uint32_t)0xC1080030L)

//
// MessageId: ERR_MB_CORE_CM_CLIENT_ALREADY_STARTED
//
// MessageText:
//
// The Client Connection Manager has already been started.
//
#define ERR_MB_CORE_CM_CLIENT_ALREADY_STARTED ((uint32_t)0xC1080031L)

//
// MessageId: ERR_MB_CORE_CM_CLIENT_NOT_ALLOWED
//
// MessageText:
//
// The action is not allowed for the Client Connection Manager.
//
#define ERR_MB_CORE_CM_CLIENT_NOT_ALLOWED ((uint32_t)0xC1080032L)

//
// MessageId: ERR_MB_CORE_CM_CLIENT_TIMEOUT_CONNECT
//
// MessageText:
//
// The Client Connection Manager's Connect Timeout has expired.
//
#define ERR_MB_CORE_CM_CLIENT_TIMEOUT_CONNECT ((uint32_t)0xC1080033L)

//
// MessageId: ERR_MB_CORE_CM_CLIENT_TIMEOUT_SEND
//
// MessageText:
//
// The Client Connection Manager's Send Timeout has expired.
//
#define ERR_MB_CORE_CM_CLIENT_TIMEOUT_SEND ((uint32_t)0xC1080034L)

//
// MessageId: ERR_MB_CORE_CM_CLIENT_TIMEOUT_IDLE
//
// MessageText:
//
// The Client Connection Manager's Idle Timeout has expired.
//
#define ERR_MB_CORE_CM_CLIENT_TIMEOUT_IDLE ((uint32_t)0xC1080035L)

//
// MessageId: ERR_MB_CORE_CM_CLIENT_NO_CONNECTION_AVAILABLE
//
// MessageText:
//
// The Client Connection Manager has temporarily no connections available.
//
#define ERR_MB_CORE_CM_CLIENT_NO_CONNECTION_AVAILABLE ((uint32_t)0xC1080036L)

//
// MessageId: ERR_MB_CORE_SERVER_INVALID_CONFIGURATION
//
// MessageText:
//
// The supplied configuration for the Server is invalid.
//
#define ERR_MB_CORE_SERVER_INVALID_CONFIGURATION ((uint32_t)0xC1080040L)

//
// MessageId: ERR_MB_CORE_SERVER_TRANSACTION_EXPIRED
//
// MessageText:
//
// Server transaction has expired.
//
#define ERR_MB_CORE_SERVER_TRANSACTION_EXPIRED ((uint32_t)0xC1080041L)

//
// MessageId: ERR_MB_CORE_SERVER_NO_RESOURCES
//
// MessageText:
//
// Server is temporarily out of resources.
//
#define ERR_MB_CORE_SERVER_NO_RESOURCES  ((uint32_t)0xC1080042L)

//
// MessageId: ERR_MB_CORE_SERVER_ASYNC_REQUEST_IN_PROGRESS
//
// MessageText:
//
// This error code should be returned by the user in case he cannot process a server request synchronously.
//
#define ERR_MB_CORE_SERVER_ASYNC_REQUEST_IN_PROGRESS ((uint32_t)0xC1080043L)

//
// MessageId: ERR_MB_CORE_SERVER_NOT_ALLOWED
//
// MessageText:
//
// The action is not allowed for the Server.
//
#define ERR_MB_CORE_SERVER_NOT_ALLOWED   ((uint32_t)0xC1080044L)

//
// MessageId: ERR_MB_CORE_CLIENT_INVALID_CONFIGURATION
//
// MessageText:
//
// The supplied configuration for the Client is invalid.
//
#define ERR_MB_CORE_CLIENT_INVALID_CONFIGURATION ((uint32_t)0xC1080050L)

//
// MessageId: ERR_MB_CORE_CLIENT_NO_RESOURCES
//
// MessageText:
//
// Client is temporarily out of resources.
//
#define ERR_MB_CORE_CLIENT_NO_RESOURCES  ((uint32_t)0xC1080051L)

//
// MessageId: ERR_MB_CORE_CLIENT_TRANSACTION_TIMEOUT
//
// MessageText:
//
// Client transaction's timeout has expired.
//
#define ERR_MB_CORE_CLIENT_TRANSACTION_TIMEOUT ((uint32_t)0xC1080052L)

//
// MessageId: ERR_MB_CORE_CLIENT_NOT_ALLOWED
//
// MessageText:
//
// The action is not allowed for the Client.
//
#define ERR_MB_CORE_CLIENT_NOT_ALLOWED   ((uint32_t)0xC1080053L)

//
// MessageId: ERR_MB_CORE_CLIENT_TRANSACTION_ABORTED
//
// MessageText:
//
// Client transaction has been aborted.
//
#define ERR_MB_CORE_CLIENT_TRANSACTION_ABORTED ((uint32_t)0xC1080054L)

#endif  /* __MB_CORE_RESULTS_H */
