# Software_modbus_VX_1700 - Industrial Multi-Protocol Gateway Technical Analysis

> **Project Path**: C:\Users\14010\Desktop\work\Software_modbus_VX_1700  
> **MCU**: STM32F205RBT6 (ARM Cortex-M3, 120MHz)  
> **Analysis Date**: 2026-03-18  
> **Analyzer**: 小瓦 (Xiao Wa)

---

## 📋 Chapter 1: Project Overview

### 1.1 What Is This Product?

This is an **Industrial Multi-Protocol Gateway** based on STM32F205 + LAN9252 (EtherCAT):

| Core Function | Description |
|---------------|-------------|
| **PLC Communication** | EtherCAT (Master) via LAN9252 |
| **Slave Communication** | Modbus RTU (RS-485) - up to 32 slaves |
| **Configuration** | Socket (TCP) for configuration software |
| **Operating System** | FreeRTOS / µC/OS-III |
| **Data Exchange** | Cyclic scanning (上行/下行) |

### 1.2 Why This Design?

```
┌─────────────────────────────────────────────────────────────────┐
│                         Design Goals                            │
├─────────────────────────────────────────────────────────────────┤
│  1. Protocol Bridge → Modbus RTU ↔ EtherCAT data mapping      │
│  2. Real-time → EtherCAT sub-millisecond sync                │
│  3. Configurable → Socket-based configuration               │
│  4. Reliability → Watchdog + LED + Error recovery          │
└─────────────────────────────────────────────────────────────────┘
```

---

## 📂 Chapter 2: Directory Structure

```
Software_modbus_VX_1700/
├── APP/
│   ├── main.c/main.h              # Main entry
│   ├── Common/                    # Common modules
│   │   ├── inc/ComTypes.h        # Types & error codes
│   │   └── opt/GwOptions.h       # Gateway options
│   ├── Communication/            # Communication modules
│   │   ├── MbCommunication.c    # Modbus RTU
│   │   ├── EtherCATCommunication.c
│   │   └── SocketCommunication.c
│   ├── Init/GwInit.c            # Core initialization
│   └── Scan/                     # Scan tasks (108KB!)
│       ├── Scan.c               # Main scan logic
│       ├── MbsInteractive.c    # Modbus interaction
│       └── PlcInteractive.c    # PLC interaction
├── Drivers/EtherCATAdapter/    # Drivers
│   ├── ET1100Driver/           # LAN9252 driver
│   └── EtherCAT/               # EtherCAT stack
├── BSP/                         # Board support
├── Protocol/modbus/            # Modbus stack
├── FreeRTOS/                   # RTOS
├── cifXToolkit/                # Hilscher cifX toolkit
└── PRJ/IAR/                   # IAR project
```

---

## 🏗️ Chapter 3: System Architecture

### 3.1 Layered Architecture

```
┌─────────────────────────────────────────────────────────────────┐
│                     Application Layer (APP)                    │
│  main.c - CreateScanTasks() / SPI1_Init() / IO_Init()        │
├─────────────────────────────────────────────────────────────────┤
│                    FreeRTOS Task Scheduling                    │
│  ScanPLCManagerTask | ScanSlaveStationManager                │
├─────────────────────────────────────────────────────────────────┤
│                       Driver Layer                             │
│  LAN9252 | SPI1+DMA | UART | GPIO                           │
├─────────────────────────────────────────────────────────────────┤
│                    Protocol Stack Layer                       │
│  Modbus RTU (Slave) | EtherCAT (Master) | Socket TCP       │
├─────────────────────────────────────────────────────────────────┤
│                        cifX Toolkit                           │
├─────────────────────────────────────────────────────────────────┤
│                      FreeRTOS Kernel                          │
├─────────────────────────────────────────────────────────────────┤
│                     BSP / CMSIS                               │
├─────────────────────────────────────────────────────────────────┤
│                        Hardware                               │
│              STM32F205RBT6 + LAN9252                         │
└─────────────────────────────────────────────────────────────────┘
```

### 3.2 Data Flow

```
EtherCAT Master (PLC)
       │
       ▼ EtherCAT Frame
LAN9252 ESC
       │
       ▼ SPI1+DMA
STM32F205
       │
       ├─► ScanPLCManagerTask      (PLC ↔ EtherCAT)
       │
       └─► ScanSlaveStationManager (EtherCAT ↔ Modbus RTU)
              │
              ▼ Modbus RTU RS-485
Slave1 ←→ Slave2 ←→ ... ←→ Slave32
```

---

## 🚀 Chapter 4: Startup Flow

### 4.1 Complete Startup Flow

```
Power On → SystemInit() → main()
       │
       ▼
SystemTick_Config()    // 1kHz SysTick
       │
       ▼
SPI1_Init()           // SPI1 + DMA (LAN9252)
       │
       ▼
IO_Init()             // GPIO: LED, Buttons, IP dipswitch
       │
       ▼
IPAddress_Read()      // Read IP dipswitch (PA/PB/PD)
       │
       ▼
Netx_Reset()          // Reset LAN9252
       │
       ▼
initCifXToolkit()     // cifX init + wait Cookie
       │
       ▼
Gw_Init()             // Gateway init
       │
       ▼
CreateScanTasks()     // Create scan tasks
       │
       ▼
vTaskStartScheduler() // Start FreeRTOS
```

### 4.2 IP Address Reading

```c
// Dipswitch definition:
// PA1-PA8: Hundreds (0-9)
// PB0-PB9: Tens (0-9)  
// PD0-PD3: Ones (0-9)
// Example: Dipswitch 123 -> IP 4th octet = 123
uint8_t IPAddress_Read(void)
{
    temp1 = ReadPA(1,2,3,8);  // Hundreds
    temp2 = ReadPB(0,1,2,9); // Tens
    temp3 = ReadPD(0,1,2,3); // Ones
    return temp1*100 + temp2*10 + temp3;
}
```

### 4.3 cifX Toolkit Init

```c
// Initialization flow:
1. cifXTKitInit()           // Init toolkit
2. SerialDPM_Init()         // SPI communication init
3. Wait for Cookie (500ms)  // Wait for netX firmware
4. Check DPM address 0x00   // "BSL" or "FW  "
5. cifXTKitAddDevice()      // Add device
```

---

## 📊 Chapter 5: Core Modules

### 5.1 SPI1 Initialization (main.c)

```c
static void SPI1_Init(void)
{
    // SPI config (for LAN9252):
    // - Mode: Master
    // - CPOL: High
    // - CPHA: 2Edge
    // - Speed: 120MHz / 2 = 60MHz
    SPI_InitStruct.SPI_Mode = SPI_Mode_Master;
    SPI_InitStruct.SPI_CPOL = SPI_CPOL_High;
    SPI_InitStruct.SPI_CPHA = SPI_CPHA_2Edge;
    SPI_InitStruct.SPI_BaudRatePrescaler = SPI_BaudRatePrescaler_2;
    
    // DMA config:
    // - DMA2_Stream0: RX
    // - DMA2_Stream3: TX
}
```

### 5.2 EtherCAT Communication

```c
// Read digital input from EtherCAT
GW_InterfaceResult_e EtherCATReadOneDigital(
    uint8_t *pucEtherCATDictionaryAddrIn,
    uint8_t ucBitLocationIn,
    DigitalValue_t *ptDigitalValueOut)
{
    ucTempChar = *pucEtherCATDictionaryAddrIn;
    ucTempChar = (ucTempChar >> ucBitLocationIn) & 0x01;
    ptDigitalValueOut->data = ucTempChar;
    return E_GW_ERROR_NONE;
}
```

### 5.3 Modbus RTU Communication

```c
// Global buffers
uint16_t gusaModbusRtuRegInfo[MAX_MODBUS_RTU_REG_COUNT];  // 128 bytes
uint8_t gucaModbusRtuCoilInfo[MAX_MODBUS_RTU_COIL_COUNT/8]; // 8 bytes
Modbus485RtuControlInfo_t gtaModbus485RtuControlInfo[MAX_SLAVE_STATION_COUNT]; // 512 bytes
```

---

## 📝 Chapter 6: Key Data Structures

### 6.1 Gateway Configuration (GwOptions.h)

```c
#define ADAPTER_SUPPORT_ETHERCAT        2
#define GW_SUPPORT_UCOSIII             1
#define GW_SLAVE_STATION_COMMUNICATION_MODBUS_485_RTU  1
#define MAX_SLAVE_STATION_COUNT         32
#define RETRANSMIT_COUNT                5
```

### 6.2 Error Codes (ComTypes.h)

```c
typedef enum
{
    E_GW_ERROR_NONE = 0,
    E_GW_ERROR_NULL_PARAMETER,
    E_GW_ERROR_START_OS_INIT = 100,
    E_GW_ERROR_INIT_ENET_DRIVER,
    E_GW_ERROR_INIT_MODBUS_485_STACK,
    E_GW_ERROR_CRREATE_PLC_INTERACTIVE_TASK = 500,
    E_GW_ERROR_SEND_DOWN_DATA_TO_SLAVE,
    E_GW_ERROR_BUTT
} GW_InterfaceResult_e;
```

### 6.3 Gateway State Machine

```c
typedef enum
{
    E_GW_STATE_IDEL = 0,
    E_GW_STATE_PLATFORM_READY,
    E_GW_STATE_BUSINESS_READY,
    E_GW_STATE_UPGRADE_READY,
    E_GW_STATE_NORMAL_RUNNING,
    GW_STATE_BUTT
} GWState_e;
```

---

## 🔄 Chapter 7: Key Timing

### 7.1 Scan Cycle

```
ScanPLCManagerTask:
├─► Read EtherCAT input → Map to buffer
└─► Write EtherCAT output ← From buffer

ScanSlaveStationManager:
for (slave = 1; slave <= 32; slave++)
{
    // Upstream: Modbus Slave → EtherCAT Master
    ├─► Modbus485RtuUpDigital()   (0x01/0x02)
    └─► Modbus485RtuUpAnalog()    (0x04)
    
    // Downstream: EtherCAT Master → Modbus Slave
    ├─► Modbus485RtuDownDigital() (0x05/0x0F)
    └─► Modbus485RtuDownAnalog()   (0x10)
}
```

---

## ⚠️ Chapter 8: Potential Issues

### 8.1 Hardware

| Issue | Risk | Description |
|-------|------|-------------|
| SPI DMA single-byte | 🔴 High | Low efficiency |
| IP dipswitch 3-digit | 🟡 Medium | Limited to 0-999 |
| No external watchdog | 🟡 Medium | Only internal IWDG |

### 8.2 Software

| Issue | Risk | Description |
|-------|------|-------------|
| Scan.c 108KB single file | 🔴 High | Hard to maintain |
| Same task priority | 🟡 Medium | Priority inversion risk |
| Cookie polling | 🟡 Medium | Wastes CPU |

---

## 💡 Chapter 9: Optimization Suggestions

### 9.1 Code Architecture

```c
// Split Scan.c into:
// - Scan_Init.c
// - Scan_PLC.c
// - Scan_Slave.c
// - Scan_Diagnose.c
```

### 9.2 Event-Driven

```c
// Replace polling with events/semaphores
xSemaphoreTake(xECATCookieSem, portMAX_DELAY);
```

### 9.3 DMA Optimization

```c
// Use DMA double buffering for batch transfers
```

---

## 📌 Appendix

### A. Pin Configuration

```
STM32F205RBT6         Function
─────────────────────────────────
PA4             ────────────  SPI1_CS (LAN9252)
PA5             ────────────  SPI1_SCK
PA6             ────────────  SPI1_MISO
PA7             ────────────  SPI1_MOSI
PB13            ────────────  netX_RST
PB3/4/7        ────────────  LED SYS/RUN/ERR
```

### B. Build

```bash
# IAR Embedded Workbench 8.x
# Chip: STM32F205RBT6
# Clock: 120MHz
```

---

*Document generated: 2026-03-18*
