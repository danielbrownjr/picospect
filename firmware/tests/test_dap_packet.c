#include <assert.h>
#include "../overlay/dap_packet_policy.h"
int main(void) {
    uint8_t p[64] = {0x11};
    assert(!ps_dap_packet_valid(p,0));
    assert(!ps_dap_packet_valid(p,4));
    assert(ps_dap_packet_valid(p,5));
    assert(!ps_dap_packet_valid(p,65));
    p[0]=0x05; p[1]=0; p[2]=15;
    for (unsigned i=3;i<18;i++) p[i]=2;
    assert(ps_dap_packet_valid(p,18));
    p[2]=16; p[18]=2;
    assert(!ps_dap_packet_valid(p,19));
    p[2]=1; p[3]=0;
    assert(!ps_dap_packet_valid(p,7));
    assert(ps_dap_packet_valid(p,8));
    p[3]=0x82; assert(!ps_dap_packet_valid(p,8));
    p[0]=0x06; p[2]=15; p[3]=0; p[4]=2;
    assert(ps_dap_packet_valid(p,5));
    p[2]=16; assert(!ps_dap_packet_valid(p,5));
    p[0]=0x1d; p[1]=1; p[2]=0;
    assert(!ps_dap_packet_valid(p,10));
    assert(ps_dap_packet_valid(p,11));
    p[0]=0x7f; assert(!ps_dap_packet_valid(p,64));
    p[0]=0x10; p[2]=1; assert(!ps_dap_packet_valid(p,7));
    p[0]=0x07; assert(ps_dap_no_reply(p,1));
    assert(ps_dap_no_reply(p,64)); assert(!ps_dap_no_reply(p,0));
    assert(!ps_dap_no_reply(p,65)); assert(!ps_dap_no_reply(0,1));
    p[0]=0x10; p[2]=0; p[3]=p[4]=p[5]=p[6]=0;
    assert(ps_dap_packet_valid(p,7));
    p[6]=1; assert(!ps_dap_packet_valid(p,7));
    return 0;
}
