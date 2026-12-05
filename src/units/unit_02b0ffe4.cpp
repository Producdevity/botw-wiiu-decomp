#include "botw/ghs_intrinsics.h"

extern "C" void* fn_02b0fed8(void* p) { return (char*)p + 16; }

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_0378da14(void* handle);

namespace {
inline void destroy(void* object, int flags) {
    __schedule_barrier();
    if (object != 0) {
        fn_0378da14((char*)object + 0x10);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}
} // namespace

extern "C" void fn_02b0fee0(void* object, unsigned flags) { destroy(object, flags); }

extern "C" unsigned data_10509a44;

extern "C" float data_10509a48;

extern "C" float data_10509a4c;

extern "C" unsigned data_10509a50;

extern "C" const float data_101ab3f0;

extern "C" const float data_101ab3f4;

extern "C" void fn_02b0ffe4() {
    data_10509a44 = 0;
    data_10509a48 = data_101ab3f0;
    data_10509a4c = data_101ab3f4;
    data_10509a50 = 0x8004efu;
}
