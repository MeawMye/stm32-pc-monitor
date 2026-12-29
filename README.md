# STM32 PC Monitor

A system monitoring project that collects CPU, RAM, and network usage from a PC and displays the information as real-time graphs on an STM32-based LCD.

## Features

- CPU and RAM usage monitoring
- Network traffic monitoring
- UART-based data transmission
- Real-time graph visualization on LCD
- FreeRTOS-based data processing

## System Architecture

[File display](https://viewscreen.githubusercontent.com/markdown/mermaid?docs_host=https%3A%2F%2Fdocs.github.com\&color_mode=dark#e75ac8e7-e8b5-4ca4-8adc-355dea11d8bb)

System information collected from the PC is transmitted to the STM32 using the following packet format:

```text
$CPU:35,RAM:62,NET:120#
```

The STM32 parses received packets, stores recent measurements, and displays the data as graphs on the LCD.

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
│   │   ├── Components/         # LCD controller drivers
│   │   └── Utilities/          # Font resources
│   ├── CMSIS/
│   └── STM32F7xx_HAL_Driver/
├── Middlewares/   # FreeRTOS components
├── PCtoMCU/       # send.py, requirements.txt
└── archive/       # Previous implementations excluded from the build
```

## Data Processing Flow

[File display](https://viewscreen.githubusercontent.com/markdown/mermaid?docs_host=https%3A%2F%2Fdocs.github.com\&color_mode=dark#901f4da0-91bd-4c55-b85f-439aaef488a9)

## System-Level Experiments

Experiments conducted to better understand the underlying hardware and firmware behavior.

### EXP-002: D-Cache and SDRAM Read Performance

**Date:** December 16, 2026

Measured the impact of D-Cache on external SDRAM read performance using the DWT cycle counter.

- CPU frequency: 200 MHz
- Compiler optimization: `-O1`
- Test address: `0xC0800000`
- Access pattern: Repeated reads from the same memory address
- Iterations: 1,000
- Measurement trials: 3

| **D-Cache** | **Average Cycles** | **Execution Time** |
| ----------- | ------------------ | ------------------ |
| Disabled    | 35,240.3           | 176.202 µs         |
| Enabled     | 1,603.3            | 8.017 µs           |

**Result:** Approximately 22× speedup for the tested access pattern.

**Source:** [Core/Src/experiments.c](https://github.com/MeawMye/stm32-pc-monitor/blob/test/Core/Src/experiments.c)

> The benchmark runs before LCD initialization. Skip the benchmark block when running the monitoring application without performance testing.

### EXP-004: Write-Back Cache Observation with DMA2D

**Date:** December 28, 2026

Observed the difference between the value held in the CPU D-Cache and the older value still stored in SDRAM by using DMA2D as an independent bus master.

- Board: STM32F769I-DISCO
- CPU: ARM Cortex-M7 at 200 MHz
- Source address: `0xC0800000`
- Destination address: `0xC0800020`
- Cache line size: 32 bytes
- Transfer mode: DMA2D memory-to-memory, 1 × 1 pixel, ARGB8888

The source and destination were placed in separate cache lines. After updating the source value from 100 to 200, DMA2D transferred the value once before and once after cleaning the source cache line. The destination cache line was invalidated before each CPU read.

| **Observation point** | **Observed value** |
| --------------------- | ------------------ |
| CPU / D-Cache         | 200 (`0xC8`)       |
| DMA2D before Clean    | 100 (`0x64`)       |
| DMA2D after Clean     | 200 (`0xC8`)       |

**Result:** The CPU continued to read 200 from its D-Cache, while DMA2D read the older SDRAM value of 100 until the source cache line was cleaned. Cache Clean made the CPU's updated value visible to DMA2D.

As a follow-up verification, the same sequence was executed without an intermediate breakpoint. Both DMA2D results were stored in separate variables and checked only after the final transfer. The results remained 100 and 200, showing that the observed difference did not depend on stopping the program between transfers.

**Source:** [Core/Src/experiments.c](https://github.com/MeawMye/stm32-pc-monitor/blob/test/Core/Src/experiments.c)

> Run this experiment after SDRAM and DMA2D initialization and before LCD/application rendering setup. This experiment demonstrates memory visibility for the tested CPU cache and DMA2D access pattern.
