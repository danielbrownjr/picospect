#include <assert.h>
#include "../overlay/session_policy.h"
int main(void) {
    assert(!ps_session_cancelled(false,1,2,true,0,3000000));
    assert(!ps_session_cancelled(true,1,1,false,0,1999999));
    assert(ps_session_cancelled(true,1,1,false,0,2000000));
    assert(ps_session_cancelled(true,1,2,false,0,1));
    assert(ps_session_cancelled(true,1,1,true,0,1));
    assert(ps_session_cancelled(true,UINT32_MAX,0,false,0,1));
    assert(!ps_session_cancelled(true,1,1,false,UINT64_MAX-4,5));
    assert(ps_session_cancelled(true,1,1,false,UINT64_MAX-4,1999995));
    return 0;
}
