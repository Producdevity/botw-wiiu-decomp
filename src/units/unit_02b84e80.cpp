#include "botw/ghs_intrinsics.h"

typedef int s32;

extern "C" void fn_0308e6d0(void*);

struct DualInterfaceObject;

extern "C" void fn_039883bc(DualInterfaceObject*, unsigned);

namespace {
inline void destroy(void* object, unsigned flags) {
    __schedule_barrier();
    if (object != 0) {
        fn_039883bc((DualInterfaceObject*)((char*)object + 0x44), 2U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}
} // namespace

extern "C" void fn_02b84ab8(void* object, s32 flags) { destroy(object, flags); }

extern "C" void* fn_02b84e08(void* p) { return (char*)p + 68; }

extern "C" unsigned data_1050cd38;

extern "C" float data_1050cd3c;

extern "C" float data_1050cd40;

extern "C" unsigned data_1050cd44;

extern "C" const float data_101b0cb8;

extern "C" const float data_101b0cbc;

extern "C" void fn_02b84e80() {
    data_1050cd38 = 0;
    data_1050cd3c = data_101b0cb8;
    data_1050cd40 = data_101b0cbc;
    data_1050cd44 = 0x8004efu;
}
