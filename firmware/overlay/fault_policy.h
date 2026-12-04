#ifndef PICOSPECTRE_FAULT_POLICY_H
#define PICOSPECTRE_FAULT_POLICY_H
#include <stdbool.h>
#include <stdint.h>
/* DAP packet budget is cooperative (2 s); allow additional processing.
 * USB alone feeds the watchdog, and only while DAP is making progress. */
#define PS_DAP_HEARTBEAT_MAX_US UINT64_C(2500000)
#define PS_WATCHDOG_TIMEOUT_MS 3000u
static inline bool ps_watchdog_may_feed(bool seen, uint64_t last, uint64_t now) {
    return seen && now - last < PS_DAP_HEARTBEAT_MAX_US;
}
#endif
