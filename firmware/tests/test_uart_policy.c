#include <assert.h>
#include "../overlay/uart_policy.h"
int main(void) {
    ps_uart_format f = {115200,0,0,8};
    assert(ps_uart_valid(f));
    f.baud=0; assert(!ps_uart_valid(f));
    f.baud=9728; assert(!ps_uart_valid(f));
    f.baud=115201; assert(!ps_uart_valid(f));
    f.baud=1200; assert(ps_uart_valid(f));
    f.stop=1; assert(!ps_uart_valid(f));
    f.stop=2; f.parity=2; f.bits=5; assert(ps_uart_valid(f));
    f.parity=3; assert(!ps_uart_valid(f));
    f.parity=0; f.bits=9; assert(!ps_uart_valid(f));
    for (unsigned mask=0; mask<16; ++mask)
        assert(ps_uart_may_drive(mask&1,mask&2,mask&4,mask&8)
               == (mask==13));
    assert(ps_uart_saturate(UINT32_MAX)==UINT32_MAX);
    assert(ps_uart_saturate(0)==1);
    return 0;
}
