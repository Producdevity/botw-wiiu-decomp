#include "botw/ghs_intrinsics.h"
#include "botw/teardown.h"

extern "C" bool fn_03b88ffc(void* p) { return false; }

extern "C" unsigned char fn_03b89008(void* p) { return *((unsigned char*)p + 110); }

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_03b9d0b4(void*, int);

namespace {
inline void destroy(void* object, int flags) {
    __schedule_barrier();
    if (object != 0) {
        fn_03b9d0b4((char*)object + 0x3C, 2);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}
} // namespace

extern "C" void fn_03b89014(void* object, unsigned flags) { destroy(object, flags); }

extern "C" void fn_03ba9c84(void*, float, float);

extern "C" float data_103c5c40;

extern "C" float data_103c5d50;

namespace {
struct VectorStateTarget {
    char unknown_0[0x14];
    int state;
    char unknown_18[0x34 - 0x18];
    char vector[1];
};
} // namespace

extern "C" void fn_03b8e788(void* object) {
    fn_03ba9c84(static_cast<VectorStateTarget*>(object)->vector, data_103c5d50, data_103c5c40);
    static_cast<VectorStateTarget*>(object)->state = 5;
}

extern "C" void fn_03b8f138(unsigned short* flags, int bit) {
    unsigned short mask = 1;
    unsigned short value = *flags;
    mask <<= bit;
    value |= mask;
    *flags = value;
}

extern "C" void fn_03b8f158(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" int fn_03b8f198(void* object) { return (*(unsigned char*)((char*)object + 40)) & 1; }

extern "C" void* fn_03b8f1d8(void* p) { return (char*)p + 136; }
