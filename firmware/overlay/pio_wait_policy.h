#ifndef PICOSPECTRE_PIO_WAIT_POLICY_H
#define PICOSPECTRE_PIO_WAIT_POLICY_H
#include <stdbool.h>
#include <stdint.h>
/* At the minimum nominal accepted SWCLK (~477 Hz at 125 MHz),
 * 256 clocks take ~537 ms. One second is a provisional command ceiling,
 * not a measured disconnect latency or whole DAP packet bound. */
#define PICOSPECTRE_PIO_TIMEOUT_US UINT64_C(1000000)
static inline bool picospectre_wait_expired(uint64_t start, uint64_t now) {
    return now - start >= PICOSPECTRE_PIO_TIMEOUT_US;
}
static inline bool picospectre_bit_count_valid(unsigned n, bool skip) {
    return skip ? n == 0 : n >= 1 && n <= 256;
}
#endif
