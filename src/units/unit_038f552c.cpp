#include "botw/ghs_intrinsics.h"
#include "botw/zeroed_pair.h"

extern "C" void* fn_038f1dd0(void* storage) { return zeroed_pair::construct(storage); }

extern "C" unsigned char data_10335a30[];

extern "C" unsigned char data_10335a50[];

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_030bb614(void* object, unsigned flags);

extern "C" void fn_038f1e10(void*);

extern "C" void fn_038f1eac(void* object, unsigned flags) {
    __schedule_barrier();
    if (object != 0) {
        (*(const void**)object) = data_10335a30;
        (*(const void**)((char*)object + 4)) = data_10335a50;
        fn_038f1e10(object);
        fn_030bb614((char*)object + 36, 2U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

namespace {
typedef int (*Method)(void*, int);

struct PendingVtableCallTarget {
    char unknown_0[4];
    unsigned char enabled;
    unsigned char pending;
    char unknown_6[2];
    void* const* vtable;
};
} // namespace

extern "C" void fn_038f31c4(void*);

extern "C" void fn_038f3214(void* object, int value) {
    if (static_cast<PendingVtableCallTarget*>(object)->pending != 0) {
        fn_038f31c4(object);
    }
    if (static_cast<PendingVtableCallTarget*>(object)->enabled != 0) {
        reinterpret_cast<Method>(static_cast<PendingVtableCallTarget*>(object)->vtable[9])(object,
                                                                                           value);
    }
}

extern "C" void fn_038f3280(void* object, int value) {
    if (static_cast<PendingVtableCallTarget*>(object)->pending != 0) {
        fn_038f31c4(object);
    }
    if (static_cast<PendingVtableCallTarget*>(object)->enabled != 0) {
        reinterpret_cast<Method>(static_cast<PendingVtableCallTarget*>(object)->vtable[11])(object,
                                                                                            value);
    }
}

extern "C" void fn_038f4198(void* p) { *((unsigned char*)p + 84) = 0; }
