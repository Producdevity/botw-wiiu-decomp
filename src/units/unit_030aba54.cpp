#include "botw/ghs_intrinsics.h"

extern "C" void fn_030ab290(void*);

extern "C" void fn_030bb668(void*);

extern "C" void fn_030bb69c(void*);

namespace {
struct LockedFlagsTarget {
    char unknown_0[0x54];
    char lock[0x3C];
    unsigned short flags;
};
} // namespace

extern "C" void fn_030ab310(void* self) {
    unsigned short* flags = &static_cast<LockedFlagsTarget*>(self)->flags;
    int lockedFlag = 1;
    void* lock = 0;
    if (*flags & lockedFlag) {
        lock = static_cast<LockedFlagsTarget*>(self)->lock;
        fn_030bb668(lock);
    }
    fn_030ab290(self);
    if (lock != 0) {
        fn_030bb69c(lock);
    }
}

extern "C" unsigned char data_102611b4[];

extern "C" unsigned char data_1026125c[];

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_030a96a8(void*, int);

extern "C" void fn_030a98a8(void*);

extern "C" void fn_030ab374(void* object, unsigned flags) {
    __schedule_barrier();
    if (object != 0) {
        (*(const void**)((char*)object + 12)) = data_1026125c;
        (*(const void**)((char*)object + 24)) = data_102611b4;
        fn_030a98a8(object);
        fn_030a96a8(object, 0);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" unsigned fn_030ab484(void* p) { return *(unsigned*)((char*)p + 28); }

extern "C" unsigned fn_030ab4c8(void* p) { return *(unsigned*)((char*)p + 32); }

extern "C" bool fn_030ab4d0(void* object) { return (*(int*)((char*)object + 156)) == 0; }

extern "C" bool fn_030ab4e0(void* p) { return true; }

extern "C" bool fn_030ab4e8(void* p) { return false; }
