# STM32 PC Monitor

A system monitoring project that collects CPU, RAM, and network usage
from a PC and displays the information as real-time graphs on an
STM32-based LCD.

## Features

- CPU and RAM usage monitoring
- Network traffic monitoring
- UART-based data transmission
- Real-time graph visualization on LCD
- FreeRTOS-based data processing

## System Architecture

```mermaid
flowchart LR
    PC[PC System Information]
    PY[Python Monitor]
    UART[UART Communication]
    MCU[STM32F769NI]
    LCD[LCD Graph]

    PC --> PY
    PY -->|CPU / RAM / NET| UART
    UART --> MCU
    MCU --> LCD
```

System information collected from the PC is transmitted to the STM32
using the following packet format:

```text
$CPU:35,RAM:62,NET:120#
```

The STM32 parses received packets, stores recent measurements,
and displays the data as graphs on the LCD.

## Development Environment

### Hardware

- STM32F769I-DISCO
- STM32F769NI (ARM Cortex-M7)
- 800 × 480 LCD
- UART communication

### Firmware

- STM32CubeIDE
- STM32 HAL
- FreeRTOS
- C

### PC

- Python 3
- `psutil`
- `pyserial`

## Getting Started

1. Connect the PC and STM32 board through UART.
2. Build and flash the STM32 firmware.
3. Install the required Python packages.

```bash
pip install -r PCtoMCU/requirements.txt
```

4. Configure the serial port in `PCtoMCU/send.py`.
5. Run the Python monitoring program.

```bash
python PCtoMCU/send.py
```

## Project Structure

```text
stm32-pc-monitor
├── Application/
│   ├── Inc/       # graph_history.h, packet_parser.h, ui.h
│   └── Src/       # graph_history.c, packet_parser.c, ui.c
├── Core/          # Initialization, interrupts, FreeRTOS integration
├── Drivers/
│   ├── BSP/
│   │   ├── STM32F769I-DISCO/  # Board, LCD, and SDRAM drivers
│   │   ├── Components/      # LCD controller drivers
│   │   └── Utilities/       # Font resources
│   ├── CMSIS/
│   └── STM32F7xx_HAL_Driver/
├── Middlewares/   # FreeRTOS components
├── PCtoMCU/       # send.py, requirements.txt
└── archive/       # Previous implementations excluded from the build
```

## Data Processing Flow

```mermaid
sequenceDiagram
    participant PC as Python Monitor
    participant UART as UART
    participant STM as STM32
    participant LCD as LCD

    PC->>PC: Collect CPU, RAM, and network usage
    PC->>UART: Transmit monitoring packet
    UART->>STM: Interrupt-based reception
    STM->>STM: Parse and store data
    STM->>LCD: Update graphs
```

## System-Level Experiments

Experiments conducted to better understand the underlying hardware
and firmware behavior of this project.

### EXP-002: D-Cache and SDRAM Read Performance

**Date:** December 16, 2026

Measured the impact of D-Cache on external SDRAM read performance
using the DWT cycle counter.

- CPU frequency: 200 MHz
- Compiler optimization: `-O1`
- Test address: `0xC0800000`
- Access pattern: Repeated reads from the same memory address
- Iterations: 1,000
- Measurement trials: 3

| D-Cache | Average Cycles | Execution Time |
|---|---:|---:|
| Disabled | 35,240.3 | 176.202 µs |
| Enabled | 1,603.3 | 8.017 µs |

**Result:** Approximately 22× speedup for the tested access pattern.

**Source:** [Core/Src/main.c](Core/Src/main.c)

> The benchmark runs before LCD initialization. Skip the benchmark
> block when running the monitoring application without performance
> testing.