#include "botw/ghs_intrinsics.h"

extern "C" bool fn_02b05204(void* p) { return false; }

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_0378da14(void* handle);

static void destroy(void* object, unsigned flags) {
    __schedule_barrier();
    if (object != 0) {
        fn_0378da14(object);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" void fn_02b05224(void* object, unsigned flags) { destroy(object, flags); }

extern "C" unsigned data_105095ec;

extern "C" float data_105095f0;

extern "C" float data_105095f4;

extern "C" unsigned data_105095f8;

extern "C" const float data_101aa29c;

extern "C" const float data_101aa2a0;

extern "C" void fn_02b05274() {
    data_105095ec = 0;
    data_105095f0 = data_101aa29c;
    data_105095f4 = data_101aa2a0;
    data_105095f8 = 0x8004efu;
}
