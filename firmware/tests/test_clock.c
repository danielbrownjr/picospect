#include <assert.h>
#include <stdint.h>
#include "../overlay/clock_policy.h"

int main(void) {
    uint16_t div = 999;
    assert(!picospectre_clock_divider(125000000, 0, &div));
    assert(div == 999);
    assert(!picospectre_clock_divider(0, 1000000, &div));
    assert(!picospectre_clock_divider(125000000, 1000000, 0));
    assert(picospectre_clock_divider(125000000, 31250001, &div));
    assert(div == 1);
    assert(!picospectre_clock_divider(3, 1, &div));
    assert(!picospectre_clock_divider(125000000, 476, &div));
    assert(picospectre_clock_divider(125000000, 477, &div));
    assert(div == 65514u);
    assert(picospectre_clock_divider(125000000, 1000000, &div));
    assert(div == 32);
    assert(picospectre_clock_divider(125000000, 31250000, &div));
    assert(div == 1);
    for (uint32_t hz = 1000; hz <= 10000000; hz += 997) {
        assert(picospectre_clock_divider(125000000, hz, &div));
        assert((uint64_t)div * 4u * hz >= 125000000u);
    }
    /* UINT32_MAX byte decoding and frequency bounds must not wrap. */
    assert(picospectre_clock_divider(125000000, UINT32_MAX, &div));
    assert(div == 1);
    assert(picospectre_clock_divider(UINT32_MAX, 1000000, &div));
    assert(div == 1074);
    return 0;
}
