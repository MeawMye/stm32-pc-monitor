#ifndef EXPERIMENTS_H
#define EXPERIMENTS_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* EXP-002: D-Cache and SDRAM Read Performance Benchmark */
void EXP002_DCache_Test(void);

/* Most recent trial results, in CPU cycles. */
extern volatile uint32_t exp002_cycles_off;
extern volatile uint32_t exp002_cycles_on;

#ifdef __cplusplus
}
#endif

#endif /* EXPERIMENTS_H */
