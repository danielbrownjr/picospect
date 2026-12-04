#ifndef PICOSPECTRE_SESSION_POLICY_H
#define PICOSPECTRE_SESSION_POLICY_H
#include <stdbool.h>
#include <stdint.h>
#define PS_PACKET_TIMEOUT_US UINT64_C(2000000)
static inline bool ps_session_cancelled(bool executing, uint32_t claimed,
        uint32_t current, bool fault, uint64_t start, uint64_t now) {
    return executing && (claimed != current || fault ||
                          now - start >= PS_PACKET_TIMEOUT_US);
}
#endif
