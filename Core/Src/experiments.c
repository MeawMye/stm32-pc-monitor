#include "experiments.h"
#include "main.h"

extern DMA2D_HandleTypeDef hdma2d;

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



/* Keep EXP-004 results available to the debugger after the function returns. */
volatile uint32_t exp004_cpu_read;
volatile uint32_t exp004_dma_before_clean;
volatile uint32_t exp004_dma_after_clean;

/**
 * EXP-004: Write-Back Cache Observation with DMA2D
 *
 * Date: 2026-12-28
 *
 * Objective:
 *   Observe the difference between the CPU D-Cache and SDRAM
 *   using DMA2D as an independent bus master.
 *
 * Test Method:
 *   - Source:      0xC0800000
 *   - Destination: 0xC0800020
 *   - Use separate 32-byte cache lines.
 *   - Update the source value from 100 to 200.
 *   - Run DMA2D before and after cleaning the source cache line.
 *   - Invalidate the destination cache line before each CPU read.
 *
 * Results:
 *   - CPU / D-Cache:          200
 *   - DMA2D before Clean:     100
 *   - DMA2D after Clean:      200
 *
 * Follow-up Verification:
 *   - Repeated the sequence without an intermediate breakpoint.
 *   - Stored both DMA2D results in separate variables.
 *   - The results remained 100 and 200.
 *
 * Notes:
 *   - Run after SDRAM and DMA2D initialization.
 *   - Volatile variables keep the results available to the debugger.
 */

void EXP004_DCache_DMA2D_Test(void)
{
    volatile uint32_t *srcPtr =
        (volatile uint32_t *)0xC0800000;

    volatile uint32_t *dstPtr =
        (volatile uint32_t *)0xC0800020;

    // 1. Initialize source and prepare destination
    *srcPtr = 100;

    SCB_CleanDCache_by_Addr((uint32_t *)srcPtr, 32);
    SCB_CleanInvalidateDCache_by_Addr((uint32_t *)dstPtr, 32);

    // 2. Create a dirty source cache line
    exp004_cpu_read = *srcPtr;

    *srcPtr = 200;
    __DSB();

    exp004_cpu_read = *srcPtr;

    // 3. DMA2D transfer before cleaning source cache
    if (HAL_DMA2D_Start(&hdma2d,
                        (uint32_t)srcPtr,
                        (uint32_t)dstPtr,
                        1, 1) != HAL_OK)
    {
        Error_Handler();
    }

    if (HAL_DMA2D_PollForTransfer(&hdma2d, 100) != HAL_OK)
    {
        Error_Handler();
    }

    SCB_InvalidateDCache_by_Addr((uint32_t *)dstPtr, 32);
    exp004_dma_before_clean = *dstPtr;

    // 4. Clean source cache line
    SCB_CleanDCache_by_Addr((uint32_t *)srcPtr, 32);

    // 5. DMA2D transfer after cleaning source cache
    if (HAL_DMA2D_Start(&hdma2d,
                        (uint32_t)srcPtr,
                        (uint32_t)dstPtr,
                        1, 1) != HAL_OK)
    {
        Error_Handler();
    }

    if (HAL_DMA2D_PollForTransfer(&hdma2d, 100) != HAL_OK)
    {
        Error_Handler();
    }

    SCB_InvalidateDCache_by_Addr((uint32_t *)dstPtr, 32);
    exp004_dma_after_clean = *dstPtr;

    // End of experiment
}
