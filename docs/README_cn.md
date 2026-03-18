# Software_modbus_VX_1700 - 工业多协议网关 - 详细技术分析文档

> **项目路径**: C:\Users\14010\Desktop\work\Software_modbus_VX_1700  
> **MCU**: STM32F205RBT6 (ARM Cortex-M3, 120MHz)  
> **分析时间**: 2026-03-18  
> **分析者**: 小瓦

---

## 📋 第一章：项目整体说明

### 1.1 这是什么产品？

这是一个**工业多协议网关**，基于 STM32F205 + LAN9252 (EtherCAT) 实现多协议数据交换：

| 核心功能 | 说明 |
|---------|------|
| **PLC通信** | EtherCAT (主站) via LAN9252 |
| **从站通信** | Modbus RTU (RS-485) - 支持最多32个从站 |
| **配置通信** | Socket (TCP) - 用于组态软件配置 |
| **操作系统** | FreeRTOS / µC/OS-III |
| **数据交换** | 周期性扫描 (上行/下行) |

### 1.2 为什么这么设计？

```
┌─────────────────────────────────────────────────────────────────┐
│                         设计目标                                │
├─────────────────────────────────────────────────────────────────┤
│  1. 协议桥接 → 将 Modbus RTU 从站数据映射到 EtherCAT 网络      │
│  2. 实时性 → EtherCAT 提供亚毫秒级同步                        │
│  3. 可配置 → 支持组态软件通过 Socket 进行参数配置             │
│  4. 可靠性 → 看门狗 + LED 状态指示 + 错误恢复机制             │
└─────────────────────────────────────────────────────────────────┘
```

---

## 📂 第二章：工程目录结构解析

```
Software_modbus_VX_1700/
├── APP/                                    # 应用层代码
│   ├── main.c / main.h                    # 主入口
│   ├── Common/                             # 公共模块
│   │   ├── inc/ComTypes.h                # 通用类型/错误码定义
│   │   ├── opt/GwOptions.h               # 网关配置选项
│   │   └── src/LogManage.c, WatchDog.c
│   ├── Communication/                      # 通信模块
│   │   ├── MbCommunication.c          # Modbus RTU 通信
│   │   ├── EtherCATCommunication.c     # EtherCAT 通信
│   │   └── SocketCommunication.c       # Socket 配置通信
│   ├── Init/GwInit.c                   # 核心初始化逻辑 (3151行)
│   ├── Scan/                              # 扫描任务 (108KB!)
│   │   ├── Scan.c                     # 扫描主逻辑
│   │   ├── MbsInteractive.c        # Modbus 交互
│   │   └── PlcInteractive.c        # PLC 交互
│   └── ConfigFiles/, Configuration/
├── Drivers/EtherCATAdapter/              # 驱动层
│   ├── ET1100Driver/                    # ET1100/LAN9252 驱动
│   └── EtherCAT/                         # EtherCAT 协议栈
├── BSP/                                    # 板级支持包
├── Protocol/modbus/                       # Modbus 协议栈
├── FreeRTOS/                              # 实时操作系统
├── cifXToolkit/                           # Hilscher cifX 工具包
└── PRJ/IAR/                              # IAR 工程文件
```

---

## 🏗️ 第三章：系统架构图

### 3.1 分层架构

```
┌─────────────────────────────────────────────────────────────────┐
│                        应用层 (APP)                              │
│  main.c - CreateScanTasks() / SPI1_Init() / IO_Init()        │
├─────────────────────────────────────────────────────────────────┤
│                      FreeRTOS 任务调度层                        │
│  ScanPLCManagerTask (PLC通信) | ScanSlaveStationManager (从站)│
├─────────────────────────────────────────────────────────────────┤
│                        驱动层 (Drivers)                         │
│  LAN9252 | SPI1+DMA | UART | GPIO                              │
├─────────────────────────────────────────────────────────────────┤
│                     协议层 (Protocol Stack)                      │
│  Modbus RTU (从站) | EtherCAT (主站) | Socket TCP (组态)       │
├─────────────────────────────────────────────────────────────────┤
│                         cifX Toolkit                             │
├─────────────────────────────────────────────────────────────────┤
│                      FreeRTOS 内核                               │
├─────────────────────────────────────────────────────────────────┤
│                        BSP / CMSIS                              │
├─────────────────────────────────────────────────────────────────┤
│                          硬件                                     │
│               STM32F205RBT6 + LAN9252                          │
└─────────────────────────────────────────────────────────────────┘
```

### 3.2 数据流架构

```
EtherCAT 主站(PLC)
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
从站1 ←→ 从站2 ←→ ... ←→ 从站32
```

---

## 🚀 第四章：启动流程详解

### 4.1 整体启动流程

```
上电复位 → SystemInit() → main()
       │
       ▼
SystemTick_Config()    // 1kHz SysTick
       │
       ▼
SPI1_Init()           // SPI1 + DMA (LAN9252通信)
       │
       ▼
IO_Init()             // GPIO: LED, 按键, IP拨码
       │
       ▼
IPAddress_Read()      // 读取IP拨码开关 (PA/PB/PD)
       │
       ▼
Netx_Reset()          // 复位 LAN9252
       │
       ▼
initCifXToolkit()     // cifX初始化 + 等待Cookie
       │
       ▼
Gw_Init()             // 网关初始化
       │
       ▼
CreateScanTasks()     // 创建扫描任务
       │
       ▼
vTaskStartScheduler() // 启动FreeRTOS
```

### 4.2 IP地址读取原理

```c
// 拨码开关定义:
// PA1-PA8: 百位 (0-9)
// PB0-PB9: 十位 (0-9)  
// PD0-PD3: 个位 (0-9)
// 
// 示例: 拨码123 -> IP第4段 = 123
uint8_t IPAddress_Read(void)
{
    temp1 = 读取PA(1,2,3,8);  // 百位
    temp2 = 读取PB(0,1,2,9); // 十位
    temp3 = 读取PD(0,1,2,3); // 个位
    return temp1*100 + temp2*10 + temp3;
}
```

### 4.3 cifX Toolkit初始化

```c
// 初始化流程:
1. cifXTKitInit()           // 初始化工具包
2. SerialDPM_Init()         // SPI通信初始化
3. 等待Cookie (500ms)       // 等待netX firmware启动
4. 检查DPM地址0x00处Cookie  // "BSL" 或 "FW  "
5. cifXTKitAddDevice()     // 添加设备
```

### 4.4 FreeRTOS任务创建

```c
GW_InterfaceResult_e CreateScanTasks()
{
    // 任务1: PLC交互任务
    ScanPLCManagerTaskHandle = osThreadNew(
        ScanPLCManager, 
        NULL, 
        { .name="ScanPLCManagerTask", .stack_size=128*20, .priority=osPriorityNormal }
    );

    // 任务2: 从站交互任务  
    ScanSlaveStationManagerHandle = osThreadNew(
        ScanSlaveStationManager,
        NULL,
        { .name="ScanSlaveStationManager", .stack_size=128*20, .priority=osPriorityNormal }
    );
}
```

---

## 📊 第五章：核心模块详细分析

### 5.1 main.c - SPI1初始化

```c
static void SPI1_Init(void)
{
    // SPI配置 (用于LAN9252通信):
    // - 模式: Master
    // - CPOL: High (空闲时钟高)
    // - CPHA: 2Edge (第二个边沿采样)
    // - 速率: 120MHz / 2 = 60MHz
    SPI_InitStruct.SPI_Mode = SPI_Mode_Master;
    SPI_InitStruct.SPI_CPOL = SPI_CPOL_High;
    SPI_InitStruct.SPI_CPHA = SPI_CPHA_2Edge;
    SPI_InitStruct.SPI_BaudRatePrescaler = SPI_BaudRatePrescaler_2;
    
    // DMA配置:
    // - DMA2_Stream0: RX
    // - DMA2_Stream3: TX
    DMA_Init(DMA2_Stream0, &tDMA_InitStruct);
    DMA_Init(DMA2_Stream3, &tDMA_InitStruct);
}
```

### 5.2 EtherCAT通信模块

```c
// EtherCATCommunication.c - 读取数字量
GW_InterfaceResult_e EtherCATReadOneDigital(
    uint8_t *pucEtherCATDictionaryAddrIn,  // 对象字典地址
    uint8_t ucBitLocationIn,               // 比特位置
    DigitalValue_t *ptDigitalValueOut      // 输出值
)
{
    // 从对象字典中读取指定比特位
    ucTempChar = *pucEtherCATDictionaryAddrIn;
    ucTempChar = (ucTempChar >> ucBitLocationIn) & 0x01;
    ptDigitalValueOut->data = ucTempChar;
    
    return E_GW_ERROR_NONE;
}
```

### 5.3 Modbus RTU通信模块

```c
// MbCommunication.c - 全局数据缓冲区
// 读/写寄存器信息 (128字节)
uint16_t gusaModbusRtuRegInfo[MAX_MODBUS_RTU_REG_COUNT];

// 读/写线圈状态 (8字节)
uint8_t gucaModbusRtuCoilInfo[MAX_MODBUS_RTU_COIL_COUNT / 8];

// 从站控制信息 (512字节, 32从站 × 16字节)
Modbus485RtuControlInfo_t gtaModbus485RtuControlInfo[MAX_SLAVE_STATION_COUNT];
```

### 5.4 扫描任务核心逻辑

```c
// Scan.c - 扫描策略类型
typedef enum
{
    E_GW_SCAN_STRATEGY_NORMAL = 0,              // 正常扫描
    E_GW_SCAN_STRATEGY_INCLUDE_SPEED,         // 含高速模块
    E_GW_SCAN_STRATEGY_INCLUDE_SYNC,          // 含同步模块
    E_GW_SCAN_STRATEGY_INCLUDE_SPEEND_AND_SYNC // 高速+同步
} ScanStrategy_e;

// 扫描数据类型
typedef enum
{
    E_SCAN_DATA_TYPE_GW_WARN,                 // 网关告警
    E_SCAN_DATA_TYPE_GW_DIAGNOSIS,           // 网关诊断
    E_SCAN_DATA_TYPE_SLAVE_SERVICE_DOWN_DIGITAL, // 下行数字量
    E_SCAN_DATA_TYPE_SLAVE_SERVICE_DOWN_ANALOG, // 下行模拟量
    E_SCAN_DATA_TYPE_SLAVE_SERVICE_UP_DIGITAL,  // 上行数字量
    E_SCAN_DATA_TYPE_SLAVE_SERVICE_UP_ANALOG,   // 上行模拟量
    E_SCAN_DATA_TYPE_SLAVE_WARN,               // 从站告警
    E_SCAN_DATA_TYPE_SLAVE_DIAGNOSIS          // 从站诊断
} ScanDataType_e;
```

---

## 📝 第六章：关键数据结构

### 6.1 网关配置 (GwOptions.h)

```c
// 关键配置选项
#define ADAPTER_SUPPORT_ETHERCAT        2    // 支持EtherCAT
#define GW_SUPPORT_UCOSIII             1    // 使用µC/OS-III
#define GW_SLAVE_STATION_COMMUNICATION_MODBUS_485_RTU  1  // Modbus RTU
#define GW_CONFIGURATION_COMMUNICATION_SOCKET  1  // Socket配置
#define MAX_SLAVE_STATION_COUNT         32   // 最多32个从站
#define SLAVE_START_STATION_NUM         1    // 从站起始号
#define RETRANSMIT_COUNT                5    // 重传次数
```

### 6.2 错误码定义 (ComTypes.h)

```c
typedef enum
{
    E_GW_ERROR_NONE = 0,                    // 成功
    E_GW_ERROR_NULL_PARAMETER,              // 空指针
    
    // 初始化错误 (100-199)
    E_GW_ERROR_START_OS_INIT = 100,
    E_GW_ERROR_INIT_ENET_DRIVER,
    E_GW_ERROR_INIT_MODBUS_485_STACK,
    
    // 扫描错误 (500-599)
    E_GW_ERROR_CRREATE_PLC_INTERACTIVE_TASK = 500,
    E_GW_ERROR_SEND_DOWN_DATA_TO_SLAVE,
    E_GW_ERROR_RECIEVE_UP_DATA_FROM_SALVE,
    
    E_GW_ERROR_BUTT
} GW_InterfaceResult_e;
```

### 6.3 网关状态机

```c
typedef enum
{
    E_GW_STATE_IDEL = 0,              // 空闲态
    E_GW_STATE_PLATFORM_READY,        // 平台就绪态
    E_GW_STATE_BUSINESS_READY,         // 业务就绪态
    E_GW_STATE_UPGRADE_READY,         // 升级就绪态
    E_GW_STATE_NORMAL_RUNNING,         // 运行态
    GW_STATE_BUTT
} GWState_e;
```

---

## 🔄 第七章：关键流程时序

### 7.1 数据扫描周期

```
ScanPLCManagerTask:
├─► 读取EtherCAT输入数据 → 映射到内部缓冲区
└─► 写入EtherCAT输出数据 ← 从内部缓冲区

ScanSlaveStationManager:
for (slave = 1; slave <= 32; slave++)
{
    // 上行: Modbus从站 → EtherCAT主站
    ├─► Modbus485RtuUpDigital()   (0x01/0x02)
    └─► Modbus485RtuUpAnalog()    (0x04)
    
    // 下行: EtherCAT主站 → Modbus从站
    ├─► Modbus485RtuDownDigital() (0x05/0x0F)
    └─► Modbus485RtuDownAnalog()   (0x10)
}
```

### 7.2 LED状态指示

```c
// LED闪烁频率定义:
#define NORMAL_STATUS_FREQUENCE     5    // 运行正常: 5Hz
#define PRRT_SLAVE_STATION_LOST    1    // 从站丢失: 1Hz
#define PRRT_SLAVE_STATION_CFGERR  20   // 配置错误: 20Hz
```

---

## ⚠️ 第八章：可能存在的问题/风险点

### 8.1 硬件相关

| 问题 | 风险等级 | 说明 |
|------|----------|------|
| **SPI DMA单字节传输** | 🔴 高 | DMA每次1字节，效率低 |
| **IP拨码3位十进制** | 🟡 中 | IP第4段0-999受限 |
| **无外部看门狗** | 🟡 中 | 仅靠内部IWDG |

### 8.2 软件相关

| 问题 | 风险等级 | 说明 |
|------|----------|------|
| **Scan.c 108KB单文件** | 🔴 高 | 难以维护 |
| **任务优先级相同** | 🟡 中 | 优先级反转风险 |
| **Cookie轮询检测** | 🟡 中 | 浪费CPU |

### 8.3 通信相关

| 问题 | 风险等级 | 说明 |
|------|----------|------|
| **32从站串行轮询** | 🟡 中 | 扫描周期可能长 |
| **5次重传机制** | 🟢 低 | 合理的错误恢复 |

---

## 💡 第九章：优化建议

### 9.1 代码架构优化

```c
// 建议1: 拆分Scan.c
// 当前: 108KB单文件
// 建议: 拆分为
// - Scan_Init.c      (初始化)
// - Scan_PLC.c       (PLC交互)
// - Scan_Slave.c    (从站交互)
// - Scan_Diagnose.c (诊断处理)

// 建议2: 添加事件驱动
// 当前: 轮询检测Cookie
// 建议: 使用中断或信号量

// 建议3: SPI DMA批量传输
// 当前: 单字节DMA
// 建议: 使用DMA双缓冲
```

### 9.2 性能优化

```c
// 建议: 使用消息队列解耦
typedef struct {
    ScanDataType_e eDataType;
    uint8_t ucSlaveIndex;
    void *pData;
    uint16_t usDataLen;
} ScanMessage_t;

QueueHandle_t xScanQueue = xQueueCreate(10, sizeof(ScanMessage_t));
```

### 9.3 可靠性增强

```c
// 建议: 添加双看门狗
typedef struct {
    IWDG_HandleTypeDef hiwdg;   // 内部IWDG
    uint8_t ucECATAlive;         // EtherCAT心跳
    uint8_t ucModbusAlive;       // Modbus心跳
} WatchdogManager_t;
```

---

## 📌 附录

### A. 硬件连接速查

```
STM32F205RBT6           功能
─────────────────────────────────
PA4             ────────────  SPI1_CS (LAN9252)
PA5             ────────────  SPI1_SCK
PA6             ────────────  SPI1_MISO
PA7             ────────────  SPI1_MOSI

PA1,2,3,8      ────────────  IP拨码 (百位)
PB0,1,2,9      ────────────  IP拨码 (十位)
PD0,1,2,3      ────────────  IP拨码 (个位)

PB3             ────────────  LED_SYS
PB4             ────────────  LED_RUN
PB7             ────────────  LED_ERR

PB13            ────────────  netX_RST
```

### B. 关键配置文件

```
GwOptions.h     - 编译选项开关
ComTypes.h      - 类型和错误码定义
Scan.h          - 扫描相关结构定义
```

### C. 编译说明

```bash
# IAR Embedded Workbench 8.x
# 芯片: STM32F205RBT6
# 时钟: 120MHz
# 调试: J-Link
```

---

*文档生成时间: 2026-03-18*
*基于代码分析生成*
