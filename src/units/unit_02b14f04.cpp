#include "botw/ghs_intrinsics.h"
#include "botw/teardown.h"

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_0378da14(void* handle);

static void destroy(void* object, unsigned flags) {
    __schedule_barrier();
    if (object != 0) {
        fn_0378da14((char*)object + 4);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" void fn_02b14c94(void* object, unsigned flags) { destroy(object, flags); }

extern "C" void fn_02b14d4c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" const float data_101ab690;

extern "C" void fn_02b14ea8(void* p) {
    *(unsigned*)((char*)p + 8) = 0;
    *(float*)((char*)p + 12) = data_101ab690;
}
