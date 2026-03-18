/**************************************************************************************
Copyright (c) Hilscher Gesellschaft fuer Systemautomation mbH. All Rights Reserved.
***************************************************************************************
$Id: OmbIf_Results.h 106317 2022-04-15 08:27:50Z dmilkov $:

Description:
  OmbIf_Results.h
**************************************************************************************/

#ifndef __OMB_IF_RESULTS_H
#define __OMB_IF_RESULTS_H

#include<stdint.h>

/////////////////////////////////////////////////////////////////////////////////////
// OMB OmbTask Packet Status codes (Open Modbus TCP Task)
/////////////////////////////////////////////////////////////////////////////////////
// Initialization Error Codes
//
// MessageId: 0xC0600001L (No symbolic name defined)
//
// MessageText:
//
// Invalid command received.
//


//
// MessageId: ERR_OMB_IF_SEND_IP_SET_CONFIG_FAILED
//
// MessageText:
//
// Failed to forward the SET_CONFIG information to TCP_UDP task (because of a
// resource problem).
//
#define ERR_OMB_IF_SEND_IP_SET_CONFIG_FAILED ((uint32_t)0xC0600002L)

//
// MessageId: ERR_OMB_IF_SYSTEM_FUNCTION_CODE
//
// MessageText:
//
// System error: Wrong function code.
//
#define ERR_OMB_IF_SYSTEM_FUNCTION_CODE  ((uint32_t)0xC0600003L)

//
// MessageId: ERR_OMB_IF_MOD_MEM_MOD_START_ADR
//
// MessageText:
//
// IO mode: Wrong Modbus start address.
//
#define ERR_OMB_IF_MOD_MEM_MOD_START_ADR ((uint32_t)0xC0600004L)

//
// MessageId: ERR_OMB_IF_MOD_MEM_LEN
//
// MessageText:
//
// IO mode: Wrong length of Memory map.
//
#define ERR_OMB_IF_MOD_MEM_LEN           ((uint32_t)0xC0600005L)

//
// MessageId: ERR_OMB_IF_MOD_MEM_START_MEM_OFF
//
// MessageText:
//
// IO mode: Wrong start byte offset in memory map.
//
#define ERR_OMB_IF_MOD_MEM_START_MEM_OFF ((uint32_t)0xC0600006L)

//
// MessageId: ERR_OMB_IF_MOD_MEM_SYSTEM_ERROR
//
// MessageText:
//
// IO mode: System error.
//
#define ERR_OMB_IF_MOD_MEM_SYSTEM_ERROR  ((uint32_t)0xC0600007L)

//
// MessageId: ERR_OMB_IF_INVALID_STARTUP_PARAMETER_QUE_ELEM_CNT
//
// MessageText:
//
// Invalid Startup Parameter ulQueElemCnt.
//
#define ERR_OMB_IF_INVALID_STARTUP_PARAMETER_QUE_ELEM_CNT ((uint32_t)0xC0600008L)

//
// MessageId: ERR_OMB_IF_INVALID_STARTUP_PARAMETER_POOL_ELEM_CNT
//
// MessageText:
//
// Invalid Startup Parameter ulPoolElemCnt.
//
#define ERR_OMB_IF_INVALID_STARTUP_PARAMETER_POOL_ELEM_CNT ((uint32_t)0xC0600009L)

//
// MessageId: ERR_OMB_IF_INVALID_STARTUP_PARAMETER_START_FLAGS
//
// MessageText:
//
// Invalid Startup Parameter ulStartFlags.
//
#define ERR_OMB_IF_INVALID_STARTUP_PARAMETER_START_FLAGS ((uint32_t)0xC060000AL)

//
// MessageId: ERR_OMB_IF_INVALID_STARTUP_PARAMETER_OMB_CYCLE_EVENT
//
// MessageText:
//
// Invalid Startup Parameter ulOmbCycleEvent.
//
#define ERR_OMB_IF_INVALID_STARTUP_PARAMETER_OMB_CYCLE_EVENT ((uint32_t)0xC060000BL)

//
// MessageId: ERR_OMB_IF_APPLICATION_TIMER_CREATE_FAILED
//
// MessageText:
//
// Failed to create an application timer (Timer task).
//
#define ERR_OMB_IF_APPLICATION_TIMER_CREATE_FAILED ((uint32_t)0xC060000CL)

//
// MessageId: ERR_OMB_IF_APPLICATION_TIMER_INIT_PACKET_FAILED
//
// MessageText:
//
// Failed to initialize a packet of application timer (Timer task).
//
#define ERR_OMB_IF_APPLICATION_TIMER_INIT_PACKET_FAILED ((uint32_t)0xC060000DL)

//
// MessageId: ERR_OMB_IF_TCP_UDP_IDENTIFY_FAILED
//
// MessageText:
//
// Failed to identify the TCP_UDP task.
//
#define ERR_OMB_IF_TCP_UDP_IDENTIFY_FAILED ((uint32_t)0xC060000EL)

//
// MessageId: ERR_OMB_IF_TCP_UDP_QUEUE_IDENTIFY_FAILED
//
// MessageText:
//
// The queue identification of TCP_UDP task queue has failed.
//
#define ERR_OMB_IF_TCP_UDP_QUEUE_IDENTIFY_FAILED ((uint32_t)0xC060000FL)

//
// MessageId: ERR_OMB_IF_BUFFER_QUEUE_CREATE_FAILED
//
// MessageText:
//
// Creation of buffer queue failed.
//
#define ERR_OMB_IF_BUFFER_QUEUE_CREATE_FAILED ((uint32_t)0xC0600010L)

//
// MessageId: 0xC0600011L (No symbolic name defined)
//
// MessageText:
//
// No configuration available.
//


//
// MessageId: ERR_OMB_IF_FLAGS_VALUE
//
// MessageText:
//
// Invalid parameter 'Flags' (ulFlags). Either invalid bit/combination of bits is used or IP remanent store flag is set with only static IP option in IP Config Flags.
//
#define ERR_OMB_IF_FLAGS_VALUE           ((uint32_t)0xC0600012L)

// Initialization Error Codes (Numbers Message IDs are compatible to old RCS errors)
//
// MessageId: ERR_OMB_IF_SERVER_CONNECT_VALUE
//
// MessageText:
//
// Invalid parameter 'Open Server Sockets' (ulOpenServerSockets).
//
#define ERR_OMB_IF_SERVER_CONNECT_VALUE  ((uint32_t)0xC0600034L)

//
// MessageId: ERR_OMB_IF_ANSWER_TIMEOUT_VALUE
//
// MessageText:
//
// Invalid parameter 'Answer Timeout' (ulAnswerTimeout).
//
#define ERR_OMB_IF_ANSWER_TIMEOUT_VALUE  ((uint32_t)0xC0600035L)

//
// MessageId: ERR_OMB_IF_OPEN_TIMEOUT_VALUE
//
// MessageText:
//
// Invalid parameter 'Omb Open Time' (ulOmbOpenTime).
//
#define ERR_OMB_IF_OPEN_TIMEOUT_VALUE    ((uint32_t)0xC0600036L)

//
// MessageId: ERR_OMB_IF_MODE_VALUE
//
// MessageText:
//
// Invalid parameter 'Mode' (ulMode).
//
#define ERR_OMB_IF_MODE_VALUE            ((uint32_t)0xC0600037L)

//
// MessageId: ERR_OMB_IF_SEND_TIMEOUT_VALUE
//
// MessageText:
//
// Invalid parameter 'Send Timeout' (ulSendTimeout).
//
#define ERR_OMB_IF_SEND_TIMEOUT_VALUE    ((uint32_t)0xC0600038L)

//
// MessageId: ERR_OMB_IF_CONNECT_TIMEOUT_VALUE
//
// MessageText:
//
// Invalid parameter 'Connect Timeout' (ulConnectTimeout).
//
#define ERR_OMB_IF_CONNECT_TIMEOUT_VALUE ((uint32_t)0xC0600039L)

//
// MessageId: ERR_OMB_IF_CLOSE_TIMEOUT_VALUE
//
// MessageText:
//
// Invalid parameter 'Close Timeout' (ulCloseTimeout).
//
#define ERR_OMB_IF_CLOSE_TIMEOUT_VALUE   ((uint32_t)0xC060003AL)

//
// MessageId: ERR_OMB_IF_SWAB_VALUE
//
// MessageText:
//
// Invalid parameter 'Swap' (ulSwap).
//
#define ERR_OMB_IF_SWAB_VALUE            ((uint32_t)0xC060003BL)

//
// MessageId: TLR_E_OMB_OMBTASK_ERR_INIT_TCP_TASK_NOT_READY
//
// MessageText:
//
// This error code is deprecated. (TCP_UDP task not ready)
//
#define TLR_E_OMB_OMBTASK_ERR_INIT_TCP_TASK_NOT_READY ((uint32_t)0xC060003CL)

//
// MessageId: 0xC060003DL (No symbolic name defined)
//
// MessageText:
//
// This error code is deprecated. (PLC task not found.)
//


//
// MessageId: 0xC060003EL (No symbolic name defined)
//
// MessageText:
//
// This error code is deprecated.
//


//
// MessageId: 0xC060003FL (No symbolic name defined)
//
// MessageText:
//
// This error code is deprecated.
//


// Run-time Error Codes (Numbers Message IDs are compatible to old RCS errors)
//
// MessageId: 0xC060006FL (No symbolic name defined)
//
// MessageText:
//
// This error code is deprecated.
//


//
// MessageId: ERR_OMB_IF_ERR_ANSWER
//
// MessageText:
//
// TCP_UDP task answered with an error.
//
#define ERR_OMB_IF_ERR_ANSWER            ((uint32_t)0xC0600070L)

//
// MessageId: ERR_OMB_IF_ERR_STATE
//
// MessageText:
//
// No socket in specific status found.
//
#define ERR_OMB_IF_ERR_STATE             ((uint32_t)0xC0600071L)

//
// MessageId: ERR_OMB_IF_ERR_VALUE
//
// MessageText:
//
// Invalid value in command.
//
#define ERR_OMB_IF_ERR_VALUE             ((uint32_t)0xC0600072L)

//
// MessageId: ERR_OMB_IF_ERR_TCP_TASK_STATE
//
// MessageText:
//
// Error in TCP_UDP task state.
//
#define ERR_OMB_IF_ERR_TCP_TASK_STATE    ((uint32_t)0xC0600073L)

//
// MessageId: ERR_OMB_IF_ERR_MODBUS
//
// MessageText:
//
// Error in Modbus telegram.
//
#define ERR_OMB_IF_ERR_MODBUS            ((uint32_t)0xC0600074L)

//
// MessageId: ERR_OMB_IF_ERR_NO_SOCKET
//
// MessageText:
//
// No free and unused socket found.
//
#define ERR_OMB_IF_ERR_NO_SOCKET         ((uint32_t)0xC0600075L)

//
// MessageId: ERR_OMB_IF_ERR_UNKNOWN_SOCKET
//
// MessageText:
//
// TCP_UDP command for an unknown socket received.
//
#define ERR_OMB_IF_ERR_UNKNOWN_SOCKET    ((uint32_t)0xC0600076L)

//
// MessageId: ERR_OMB_IF_ERR_TIMEOUT
//
// MessageText:
//
// The timeout for the Client-Job is expired. Timeout-Count starts after target has
// received the command.
//
#define ERR_OMB_IF_ERR_TIMEOUT           ((uint32_t)0xC0600077L)

//
// MessageId: ERR_OMB_IF_ERR_UNEXPECTED_CLOSE
//
// MessageText:
//
// Socket was unexpectedly closed.
//
#define ERR_OMB_IF_ERR_UNEXPECTED_CLOSE  ((uint32_t)0xC0600078L)

//
// MessageId: ERR_OMB_IF_USER_NOT_READY
//
// MessageText:
//
// The User is not ready (not registered).
//
#define ERR_OMB_IF_USER_NOT_READY        ((uint32_t)0xC0600079L)

//
// MessageId: ERR_OMB_IF_NO_SOCKET_AVAILABLE
//
// MessageText:
//
// OMB task is not able to open sockets (TCP_UDP task is not ready).
//
#define ERR_OMB_IF_NO_SOCKET_AVAILABLE   ((uint32_t)0xC060007AL)

//
// MessageId: 0xC060007BL (No symbolic name defined)
//
// MessageText:
//
// Watchdog error.
//


//
// MessageId: ERR_OMB_IF_ERR_IP_CONFIG
//
// MessageText:
//
// TCP_UDP task is in configuration status.
//
#define ERR_OMB_IF_ERR_IP_CONFIG         ((uint32_t)0xC060007CL)

//
// MessageId: ERR_OMB_IF_PLC_TASK_NOT_INITIALIZED
//
// MessageText:
//
// No dual-port memory access.
//
#define ERR_OMB_IF_PLC_TASK_NOT_INITIALIZED ((uint32_t)0xC060007DL)

//
// MessageId: ERR_OMB_IF_SEVER_SOCKET_CLOSED
//
// MessageText:
//
// Server Socket was closed before the answer is received.
//
#define ERR_OMB_IF_SEVER_SOCKET_CLOSED   ((uint32_t)0xC060007EL)

//
// MessageId: 0xC0600097L (No symbolic name defined)
//
// MessageText:
//
// Invalid packet length detected.
//


//
// MessageId: ERR_OMB_IF_DEVICE_ADR
//
// MessageText:
//
// Invalid device address (IP address).
//
#define ERR_OMB_IF_DEVICE_ADR            ((uint32_t)0xC06000A1L)

//
// MessageId: ERR_OMB_IF_DATA_CNT
//
// MessageText:
//
// Invalid Data count.
//
#define ERR_OMB_IF_DATA_CNT              ((uint32_t)0xC06000A5L)

//
// MessageId: ERR_OMB_IF_FUNCTION
//
// MessageText:
//
// Wrong Function code. Function code is not supported.
//
#define ERR_OMB_IF_FUNCTION              ((uint32_t)0xC06000A7L)

////////// New rxC error codes, starting with a value bigger than the RCS error codes = 255  //////////
///// General OMB errors 0x0100 ... 0x01FF (reserved) /////
//
// MessageId: ERR_OMB_IF_MOD_DATA_ADR
//
// MessageText:
//
// IO mode: Wrong Modbus address. Modbus address is outside of Memory map.
//
#define ERR_OMB_IF_MOD_DATA_ADR          ((uint32_t)0xC0600100L)

//
// MessageId: ERR_OMB_IF_MOD_DATA_CNT
//
// MessageText:
//
// IO mode: Wrong Data count in conjunction with the Modbus address.
// The access area is outside of Memory map.
//
#define ERR_OMB_IF_MOD_DATA_CNT          ((uint32_t)0xC0600101L)

//
// MessageId: ERR_OMB_IF_MOD_FUNCTION_CODE
//
// MessageText:
//
// IO mode: Wrong Function code. Function code is not supported.
//
#define ERR_OMB_IF_MOD_FUNCTION_CODE     ((uint32_t)0xC0600102L)

//
// MessageId: ERR_OMB_IF_MOD_DATA_TYPE
//
// MessageText:
//
// IO mode: Wrong data type.
//
#define ERR_OMB_IF_MOD_DATA_TYPE         ((uint32_t)0xC0600103L)

//
// MessageId: ERR_OMB_IF_MOD_BIT_AREA
//
// MessageText:
//
// IO mode: Addressed coil is outside of the IO area.
//
#define ERR_OMB_IF_MOD_BIT_AREA          ((uint32_t)0xC0600104L)

//
// MessageId: 0xC0600105L (No symbolic name defined)
//
// MessageText:
//
// Request already running.
//


//
// MessageId: ERR_OMB_IF_SEND_TCP_CONFIG_RELOAD_FAILED
//
// MessageText:
//
// Failed to forward the configuration reload to TCP_UDP task (because of a
// resource problem).
//
#define ERR_OMB_IF_SEND_TCP_CONFIG_RELOAD_FAILED ((uint32_t)0xC0600106L)

//
// MessageId: ERR_OMB_IF_WRONG_CONFIG_RELOAD_STS
//
// MessageText:
//
// Wrong configuration reload state.
//
#define ERR_OMB_IF_WRONG_CONFIG_RELOAD_STS ((uint32_t)0xC0600107L)

//
// MessageId: ERR_OMB_IF_RESOURCE_OCCUPIED
//
// MessageText:
//
// System error: The requested resource is occupied.
//
#define ERR_OMB_IF_RESOURCE_OCCUPIED     ((uint32_t)0xC0600108L)

//
// MessageId: ERR_OMB_IF_AP_ALREADY_REGISTERED
//
// MessageText:
//
// An application is already registered.
//
#define ERR_OMB_IF_AP_ALREADY_REGISTERED ((uint32_t)0xC0600109L)

//
// MessageId: ERR_OMB_IF_AP_NOT_REGISTERED
//
// MessageText:
//
// An application is not registered.
//
#define ERR_OMB_IF_AP_NOT_REGISTERED     ((uint32_t)0xC060010AL)

//
// MessageId: ERR_OMB_IF_START_STOP_MODE
//
// MessageText:
//
// Wrong mode ulMode in command OMB_OMBTASK_CMD_START_STOP_OMB_REQ.
//
#define ERR_OMB_IF_START_STOP_MODE       ((uint32_t)0xC060010BL)

//
// MessageId: ERR_OMB_IF_START_STOP_STATE_CHANGE
//
// MessageText:
//
// State change request (Start/stop) in command OMB_OMBTASK_CMD_START_STOP_OMB_REQ does not make sense for current state.
//
#define ERR_OMB_IF_START_STOP_STATE_CHANGE ((uint32_t)0xC060010CL)

//
// MessageId: ERR_OMB_IF_IO_MODE_COMMAND_INVALID
//
// MessageText:
//
// IO mode: Invalid command received
//
#define ERR_OMB_IF_IO_MODE_COMMAND_INVALID ((uint32_t)0xC060010DL)

//
// MessageId: ERR_OMB_IF_STATE_NOT_RUNNING
//
// MessageText:
//
// The OMB stack is not in running state (Info status: ulTaskState is not OMB_ST_TASK_RUNNING) or the Communication state is not operating (ulCommunicationState is not RCX_COMM_STATE_OPERATE).
//
#define ERR_OMB_IF_STATE_NOT_RUNNING     ((uint32_t)0xC060010EL)

//
// MessageId: ERR_OMB_IF_MBAP_HEADER
//
// MessageText:
//
// Wrong MBAP header received (Transaction Identifier, Protocol Identifier)
//
#define ERR_OMB_IF_MBAP_HEADER           ((uint32_t)0xC060010FL)

//
// MessageId: ERR_OMB_IF_UNIT_ID
//
// MessageText:
//
// Invalid Unit identifier (ulUnitId).
//
#define ERR_OMB_IF_UNIT_ID               ((uint32_t)0xC0600110L)

//
// MessageId: ERR_OMB_IF_EXCEPTION
//
// MessageText:
//
// Invalid Exception code (ulException).
//
#define ERR_OMB_IF_EXCEPTION             ((uint32_t)0xC0600111L)

//
// MessageId: ERR_OMB_IF_MBAP_LENGTH
//
// MessageText:
//
// Invalid MBAP header Length value.
//
#define ERR_OMB_IF_MBAP_LENGTH           ((uint32_t)0xC0600112L)

//
// MessageId: ERR_OMB_IF_PDU_BYTE_COUNT
//
// MessageText:
//
// Invalid PDU Byte count.
//
#define ERR_OMB_IF_PDU_BYTE_COUNT        ((uint32_t)0xC0600113L)

//
// MessageId: ERR_OMB_IF_PDU_REF_NUMBER
//
// MessageText:
//
// Invalid PDU Reference Number (Starting Address).
//
#define ERR_OMB_IF_PDU_REF_NUMBER        ((uint32_t)0xC0600114L)

//
// MessageId: ERR_OMB_IF_PDU_DATA_CNT
//
// MessageText:
//
// Invalid PDU Data count (Quantity).
//
#define ERR_OMB_IF_PDU_DATA_CNT          ((uint32_t)0xC0600115L)

//
// MessageId: ERR_OMB_IF_PDU_VALUE
//
// MessageText:
//
// Invalid PDU Value.
//
#define ERR_OMB_IF_PDU_VALUE             ((uint32_t)0xC0600116L)

//
// MessageId: ERR_OMB_IF_DATA_ADR
//
// MessageText:
//
// Wrong Modbus address. The Modbus address is outside of the Modbus Data model (Range 0 ... 65535).
//
#define ERR_OMB_IF_DATA_ADR              ((uint32_t)0xC0600117L)

//
// MessageId: ERR_OMB_IF_DATA_ADR_CNT
//
// MessageText:
//
// Wrong Data count in conjunction with the Modbus address. The access area is outside of the Modbus Data model (Range 0 ... 65535).
//
#define ERR_OMB_IF_DATA_ADR_CNT          ((uint32_t)0xC0600118L)

//
// MessageId: ERR_OMB_IF_ERROR_DUE_TO_LIMITED_VERSION
//
// MessageText:
//
// The operations is not possible due to limited version of the firmware.
//
#define ERR_OMB_IF_ERROR_DUE_TO_LIMITED_VERSION ((uint32_t)0xC0600119L)

//
// MessageId: ERR_OMB_IF_INVALID_MAX_REGS_CNT
//
// MessageText:
//
// The maximum defined registers do not fit into the DPM IO size.
//
#define ERR_OMB_IF_INVALID_MAX_REGS_CNT  ((uint32_t)0xC060011AL)

//
// MessageId: ERR_OMB_IF_INVALID_MAX_COILS_CNT
//
// MessageText:
//
// The maximum defined coils does not fit into the DPM IO size.
//
#define ERR_OMB_IF_INVALID_MAX_COILS_CNT ((uint32_t)0xC060011BL)

//
// MessageId: ERR_OMB_IF_INVALID_FUNCTION_PARAMETERS
//
// MessageText:
//
// Any function has been called with invalid parameter.
//
#define ERR_OMB_IF_INVALID_FUNCTION_PARAMETERS ((uint32_t)0xC060011CL)

//
// MessageId: ERR_OMB_IF_PROCESS_DATA_WATCHDOG_TIME_EXPIRED
//
// MessageText:
//
// The process data watchdog has expired.
//
#define ERR_OMB_IF_PROCESS_DATA_WATCHDOG_TIME_EXPIRED ((uint32_t)0xC060011DL)

//
// MessageId: ERR_OMB_IF_INVALID_PROCESS_DATA_WATCHDOG
//
// MessageText:
//
// The process data watchdog not within allowed range - 0, 20 : 65535 (ms).
//
#define ERR_OMB_IF_INVALID_PROCESS_DATA_WATCHDOG ((uint32_t)0xC060011EL)

//
// MessageId: ERR_OMB_IF_INVALID_INACTIVE_TIMEOUT
//
// MessageText:
//
// The Inactive Timeout value not within allowed range - 0, 20 : 65535 (ms).
//
#define ERR_OMB_IF_INVALID_INACTIVE_TIMEOUT ((uint32_t)0xC060011FL)

//
// MessageId: ERR_OMB_IF_INVALID_RESERVED
//
// MessageText:
//
// Reserved field set to value different than 0.
//
#define ERR_OMB_IF_INVALID_RESERVED      ((uint32_t)0xC0600120L)

//
// MessageId: ERR_OMB_IF_NO_IP_ADDR_CFG
//
// MessageText:
//
// There is no source for an IP address (Remanent, BOOTP, DHCP, IP address parameter) specified.
//
#define ERR_OMB_IF_NO_IP_ADDR_CFG        ((uint32_t)0xC0600121L)

//
// MessageId: ERR_OMB_IF_INVALID_NETMASK
//
// MessageText:
//
// The configuration parameters contain an invalid subnet mask.
//
#define ERR_OMB_IF_INVALID_NETMASK       ((uint32_t)0xC0600122L)

//
// MessageId: ERR_OMB_IF_INVALID_IP_ADDR
//
// MessageText:
//
// The configuration parameters contain an invalid IP address.
//
#define ERR_OMB_IF_INVALID_IP_ADDR       ((uint32_t)0xC0600123L)

//
// MessageId: ERR_OMB_IF_INVALID_FLAGS_IP_CONFIG
//
// MessageText:
//
// The configuration parameters contain an invalid flag combination for manual IP configuration
//   (IP_CFG_FLAG_IP_ADDR, IP_CFG_FLAG_NET_MASK, IP_CFG_FLAG_GATEWAY).
//   Valid flag combinations are: */
//    - No flag set: No manual configuration - only DHCP and/or BOOTP
//    - IP_CFG_FLAG_IP_ADDR + IP_CFG_FLAG_NET_MASK: Local network without gateway
//    - IP_CFG_FLAG_IP_ADDR + IP_CFG_FLAG_NET_MASK + IP_CFG_FLAG_GATEWAY: Network with gateway.
//
#define ERR_OMB_IF_INVALID_FLAGS_IP_CONFIG ((uint32_t)0xC0600124L)

//
// MessageId: ERR_OMB_IF_INVALID_GATEWAY
//
// MessageText:
//
// The configuration parameters contain an invalid gateway IP address.
//
#define ERR_OMB_IF_INVALID_GATEWAY       ((uint32_t)0xC0600125L)

//
// MessageId: ERR_OMB_IF_INVALID_SYSTEM_FLAGS
//
// MessageText:
//
// The configuration parameters contain an invalid System Flags parameter value.
//
#define ERR_OMB_IF_INVALID_SYSTEM_FLAGS  ((uint32_t)0xC0600126L)

//
// MessageId: ERR_OMB_IF_INVALID_WATCHDOG
//
// MessageText:
//
// The Watchdog value not within allowed range - 0, 20 : 65535 (ms).
//
#define ERR_OMB_IF_INVALID_WATCHDOG      ((uint32_t)0xC0600127L)

//
// MessageId: ERR_OMB_IF_IO_DATA_IMAGE_OVERLAP
//
// MessageText:
//
// Data overlap in input or output data image.
//
#define ERR_OMB_IF_IO_DATA_IMAGE_OVERLAP ((uint32_t)0xC0600128L)

//
// MessageId: ERR_OMB_IF_IP_CONFLICT
//
// MessageText:
//
// There is a device with the same IP address in the network.
//
#define ERR_OMB_IF_IP_CONFLICT           ((uint32_t)0xC0600129L)

//
// MessageId: ERR_OMB_IF_AUTO_IP_TIMEOUT
//
// MessageText:
//
// Source for an Auto IP configuration (DHCP, BOOTP) was not found within a specified time.
//
#define ERR_OMB_IF_AUTO_IP_TIMEOUT       ((uint32_t)0xC060012AL)

//
// MessageId: ERR_OMB_IF_COMMAND_NOT_ALLOWED_IN_CURRENT_MODE
//
// MessageText:
//
// The packet is not allowed to be sent in current configuration mode.
//
#define ERR_OMB_IF_COMMAND_NOT_ALLOWED_IN_CURRENT_MODE ((uint32_t)0xC060012BL)

//
// MessageId: ERR_OMB_IF_INVALID_FRAME_FRAGMENTATION_TIMEOUT
//
// MessageText:
//
// The Frame Fragmentation Timeout value not within allowed range - 0, 20 : 65535 (ms).
//
#define ERR_OMB_IF_INVALID_FRAME_FRAGMENTATION_TIMEOUT ((uint32_t)0xC060012CL)

//
// MessageId: ERR_OMB_IF_EXTENDED_IO_WINDOWS_OVERLAPING_DETECTED
//
// MessageText:
//
// Attempt to create Extended IO Window fails because of overlapping with existing window.
//
#define ERR_OMB_IF_EXTENDED_IO_WINDOWS_OVERLAPING_DETECTED ((uint32_t)0xC060012DL)

//
// MessageId: ERR_OMB_IF_LIMIT_OF_IO_WINDOWS_REACHED
//
// MessageText:
//
// The max number of the supported IO Windows is reached.
//
#define ERR_OMB_IF_LIMIT_OF_IO_WINDOWS_REACHED ((uint32_t)0xC060012EL)

//
// MessageId: ERR_OMB_IF_DUPLICATE_IO_WINDOW_ID
//
// MessageText:
//
// By trying to register an IO Window, the host has sent a duplicate Window ID.
//
#define ERR_OMB_IF_DUPLICATE_IO_WINDOW_ID ((uint32_t)0xC060012FL)

//
// MessageId: ERR_OMB_IF_NO_AUTO_IP_STORED
//
// MessageText:
//
// The provided configuration expects IP Address to be set from the remanent storage, but there is none stored in the remanent memory.
//
#define ERR_OMB_IF_NO_AUTO_IP_STORED     ((uint32_t)0xC0600130L)

//
// MessageId: ERR_OMB_IF_CONFIGURED_BY_DATABASE
//
// MessageText:
//
// The device is already configured by a database file.
//
#define ERR_OMB_IF_CONFIGURED_BY_DATABASE ((uint32_t)0xC0600131L)

//
// MessageId: ERR_OMB_IF_IDENT_FIELD_INVALID_LENGTH
//
// MessageText:
//
// The provided config ident parameter not zero terminated.
//
#define ERR_OMB_IF_IDENT_FIELD_INVALID_LENGTH ((uint32_t)0xC0600132L)

//
// MessageId: ERR_OMB_IF_REMANENT_DATA_NOT_SUPPORTED
//
// MessageText:
//
// Device has no hardware support for storing of remanent data.
//
#define ERR_OMB_IF_REMANENT_DATA_NOT_SUPPORTED ((uint32_t)0xC0600133L)

#endif  /* __OMB_OMBTASK_RESULTS_H */
