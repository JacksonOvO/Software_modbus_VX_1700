# Software_modbus_VX_1700 - Industrial Multi-Protocol Gateway

> Industrial Modbus ↔ EtherCAT Gateway based on STM32F205 + LAN9252

[![English](https://img.shields.io/badge-English-blue)](docs/README_en.md)
[![中文](https://img.shields.io/badge-中文-green)](docs/README_cn.md)

---

## Quick Overview

| Parameter | Specification |
|-----------|---------------|
| MCU | STM32F205RBT6 (120MHz, ARM Cortex-M3) |
| EtherCAT IC | LAN9252 |
| Protocols | Modbus RTU (Slave), EtherCAT (Master), Socket TCP |
| OS | FreeRTOS / µC/OS-III |
| Max Slaves | 32 |
| Ethernet | 10/100M |

## Documentation

- **[中文详细技术文档](docs/README_cn.md)** - 架构分析、启动流程、核心模块、寄存器映射
- **[English Technical Documentation](docs/README_en.md)** - Architecture analysis, startup flow, core modules, register mapping

## System Architecture

```
┌─────────────────────────────────────────┐
│           Application Layer (APP)        │
│  ┌──────────┐ ┌──────────┐ ┌────────┐ │
│  │ main.c   │ │ Scan/    │ │ Commu- │ │
│  │          │ │          │ │ nication│ │
│  └──────────┘ └──────────┘ └────────┘ │
├─────────────────────────────────────────┤
│           FreeRTOS Task Layer           │
│  ScanPLCManager | ScanSlaveStationMgr │
├─────────────────────────────────────────┤
│              Driver Layer               │
│    LAN9252, SPI1+DMA, UART, GPIO       │
├─────────────────────────────────────────┤
│         Protocol Stack Layer           │
│   Modbus RTU   |   EtherCAT Master     │
├─────────────────────────────────────────┤
│              cifX Toolkit               │
├─────────────────────────────────────────┤
│           FreeRTOS Kernel               │
├─────────────────────────────────────────┤
│           BSP / CMSIS / Hardware        │
└─────────────────────────────────────────┘
```

## Key Features

- **Multi-Protocol Gateway**: Modbus RTU ↔ EtherCAT bridging
- **FreeRTOS**: Real-time multi-task scheduling
- **EtherCAT Master**: Via LAN9252 ESC
- **Modbus RTU Slave**: Up to 32 slaves, RS-485
- **Configurable**: Socket-based configuration
- **Industrial Grade**: LED status, watchdog protection

## Directory Structure

| Directory | Description |
|-----------|-------------|
| `APP/` | Application layer (main, scan, communication) |
| `Drivers/` | Hardware drivers (LAN9252, SPI, UART) |
| `BSP/` | STM32F2 board support package |
| `Protocol/` | Modbus protocol stack |
| `FreeRTOS/` | Real-time OS kernel |
| `cifXToolkit/` | Hilscher cifX network toolkit |

## Hardware Design

### Pin Configuration

| Function | Pin | Description |
|----------|-----|-------------|
| LAN9252 SPI | PA4-PA7 | SPI1: CS/SCK/MISO/MOSI |
| netX Reset | PB13 | LAN9252 reset |
| LED SYS | PB3 | System LED |
| LED RUN | PB4 | Run LED |
| LED ERR | PB7 | Error LED |
| IP Dipswitch | PA1-3,8 / PB0,1,2,9 / PD0-3 | IP address setting |

## Build Environment

- **IDE**: IAR Embedded Workbench 8.x
- **Toolchain**: ARM Compiler
- **StdLib**: STM32F2 Standard Peripherals Library
- **Debugger**: J-Link / ST-Link

## Key Modules

### 1. main.c
- `CreateScanTasks()` - Create RTOS tasks
- `SPI1_Init()` - SPI + DMA for LAN9252
- `IO_Init()` - GPIO initialization

### 2. Scan/
- `Scan.c` - Main scan logic (108KB)
- `MbsInteractive.c` - Modbus interaction
- `PlcInteractive.c` - PLC interaction

### 3. Communication/
- `MbCommunication.c` - Modbus RTU
- `EtherCATCommunication.c` - EtherCAT
- `SocketCommunication.c` - Socket config

---

*For detailed technical documentation, see [docs/](docs/) folder*
