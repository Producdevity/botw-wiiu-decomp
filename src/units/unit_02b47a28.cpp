#include "botw/teardown.h"
#include "botw/ghs_intrinsics.h"

extern "C" bool fn_02b46f58(void* p) { return true; }

extern "C" void fn_02b46f60(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_02b4c610(void* object, unsigned flags);

extern "C" void fn_02b47010(void* object, unsigned flags) {
    teardown::destroy<fn_02b4c610, 0, 0>(object, flags);
}

extern "C" void fn_02b4cda0(void* context);

extern "C" void fn_02b471c0(void* context);

extern "C" void fn_02b479a8(void* context) {
    __schedule_barrier();
    fn_02b4cda0(context);
    fn_02b471c0(context);
}
