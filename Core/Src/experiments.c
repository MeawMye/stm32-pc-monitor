#include "experiments.h"
#include "main.h"

/* Keep benchmark results available to the debugger after the function returns. */
volatile uint32_t exp002_cycles_off;
volatile uint32_t exp002_cycles_on;

/**
 * EXP-002: D-Cache and SDRAM Read Performance Benchmark
 *
 * Date: 2026-12-16
 *
 * Objective:
 *   Measure the impact of D-Cache on repeated SDRAM read operations.
 *
 * Test Environment:
 *   - Board: STM32F769I-DISCO
 *   - Processor: ARM Cortex-M7
 *   - CPU Clock: 200 MHz
 *   - Compiler Optimization: -O1
 *
 * Test Method:
 *   - Read the same SDRAM address (0xC0800000) 1,000 times.
 *   - Compare execution cycles with D-Cache enabled and disabled.
 *   - Use the DWT cycle counter (CYCCNT) for measurement.
 *   - Perform three trials to check result consistency.
 *
 * Original results (Average of 3 Trials, before function extraction):
 *   - D-Cache OFF: 35,240.3 cycles (176.202 us)
 *   - D-Cache ON :  1,603.3 cycles (  8.017 us)
 *   - Speedup    : 21.98x
 *   - Execution Time Reduction: 95.45%
 *
 * Notes:
 *   - Run this benchmark after SDRAM initialization and before LCD setup.
 *   - Confirm that 0xC0800000 is unused before writing to that address.
 *   - Repeat measurements after moving the code into this function.
 *   - Volatile is used to prevent the compiler from eliminating
 *     repeated memory reads.
 *   - Optimization level -O1 was used to work around unexpected
 *     behavior observed during D-Cache disabling under -O0.
 *     The root cause has not been fully confirmed.
 *   - The results represent this specific memory access pattern,
 *     not overall application performance.
 */
void EXP002_DCache_Test(void)
{
    /* Cache Benchmark Test - START */

    CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;

    /* DWT Software Lock 해제 */
    *(volatile uint32_t *)0xE0001FB0 = 0xC5ACCE55U;

    DWT->CYCCNT = 0;
    DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk;

    volatile uint32_t *testPtr =
        (volatile uint32_t *)0xC0800000;

    /* 1. D-Cache OFF */

    SCB_DisableDCache();

    uint32_t originalData = *testPtr;
    *testPtr = 1234;

    __DSB();

    uint32_t start = DWT->CYCCNT;

    for (int i = 0; i < 1000; i++)
    {
        (void)*testPtr;
    }

    __DSB();

    uint32_t end = DWT->CYCCNT;

    exp002_cycles_off = end - start;

    /* 2. D-Cache ON */

    SCB_EnableDCache();

    start = DWT->CYCCNT;

    for (int i = 0; i < 1000; i++)
    {
        (void)*testPtr;
    }

    __DSB();

    end = DWT->CYCCNT;

    exp002_cycles_on = end - start;

    /* 3. Restore original data */

    *testPtr = originalData;
    __DSB();

    /* Cache Benchmark Test - END */
}
