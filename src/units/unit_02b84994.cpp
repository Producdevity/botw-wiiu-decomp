#include "botw/ghs_intrinsics.h"

extern "C" void fn_0308e6d0(void*);

struct DualInterfaceObject;

extern "C" void fn_039883bc(DualInterfaceObject*, unsigned);

namespace {
inline void destroy(void* object, int flags) {
    __schedule_barrier();
    if (object != 0) {
        fn_039883bc((DualInterfaceObject*)((char*)object + 0x48), 2U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}
} // namespace

extern "C" void fn_02b84674(void* object, unsigned flags) { destroy(object, flags); }

extern "C" void* fn_02b84924(void* p) { return (char*)p + 72; }

extern "C" unsigned data_1050cd28;

extern "C" float data_1050cd2c;

extern "C" float data_1050cd30;

extern "C" unsigned data_1050cd34;

extern "C" const float data_101b0c84;

extern "C" const float data_101b0c88;

extern "C" void fn_02b84994() {
    data_1050cd28 = 0;
    data_1050cd2c = data_101b0c84;
    data_1050cd30 = data_101b0c88;
    data_1050cd34 = 0x8004efu;
}
