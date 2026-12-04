#include <assert.h>
#include <stdint.h>
#include "../overlay/pio_wait_policy.h"
int main(void) {
    assert(!picospectre_wait_expired(0, 999999));
    assert(picospectre_wait_expired(0, 1000000));
    assert(picospectre_wait_expired(17, 1000018));
    assert(!picospectre_wait_expired(UINT64_MAX - 5, 2));
    assert(picospectre_wait_expired(UINT64_MAX - 5, 999994));
    assert(picospectre_bit_count_valid(0, true));
    assert(!picospectre_bit_count_valid(1, true));
    assert(!picospectre_bit_count_valid(0, false));
    assert(picospectre_bit_count_valid(1, false));
    assert(picospectre_bit_count_valid(256, false));
    assert(!picospectre_bit_count_valid(257, false));
    return 0;
}
