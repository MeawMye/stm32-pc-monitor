#ifndef EXPERIMENTS_H
#define EXPERIMENTS_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* -------------------------------------------------------------------------- */
/* EXP-002: D-Cache and SDRAM Read Performance Benchmark                      */
/* -------------------------------------------------------------------------- */

void EXP002_DCache_Test(void);

/* Most recent EXP-002 benchmark results, in CPU cycles. */
extern volatile uint32_t exp002_cycles_off;
extern volatile uint32_t exp002_cycles_on;


/* -------------------------------------------------------------------------- */
/* EXP-004: Write-Back Cache Observation with DMA2D                           */
/* -------------------------------------------------------------------------- */

void EXP004_DCache_DMA2D_Test(void);

/* Most recent EXP-004 DMA2D observation results. */
extern volatile uint32_t exp004_cpu_read;
extern volatile uint32_t exp004_dma_before_clean;
extern volatile uint32_t exp004_dma_after_clean;


#ifdef __cplusplus
}
#endif

#endif /* EXPERIMENTS_H */
