#ifndef PICOSPECTRE_CLOCK_POLICY_H
#define PICOSPECTRE_CLOCK_POLICY_H
#include <stdbool.h>
#include <stdint.h>

/* The pinned raw SWD PIO program uses four cycles per SWCLK period.
 * Only accept representable requests; never silently divide by zero or
 * round the actual frequency above the requested value.
 */
static inline bool picospectre_clock_divider(uint32_t sys_hz,
        uint32_t request_hz, uint16_t *divider) {
    if (!sys_hz || !request_hz || !divider) return false;
    uint64_t denom = (uint64_t)request_hz * 4u;
    uint64_t div = ((uint64_t)sys_hz + denom - 1u) / denom;
    if (!div || div > 65535u || request_hz > sys_hz / 4u)
        return false;
    *divider = (uint16_t)div;
    return true;
}
#endif
