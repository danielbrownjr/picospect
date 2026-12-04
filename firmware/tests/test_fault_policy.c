#include <assert.h>
#include "../overlay/fault_policy.h"
int main(void) {
    assert(!ps_watchdog_may_feed(false, 0, 0));
    assert(ps_watchdog_may_feed(true, 0, 0));
    assert(ps_watchdog_may_feed(true, 10, 2500009));
    assert(!ps_watchdog_may_feed(true, 10, 2500010));
    assert(ps_watchdog_may_feed(true, UINT64_MAX-4, 5));
    assert(!ps_watchdog_may_feed(true, UINT64_MAX-4, 2499995));
    return 0;
}
