#include "botw/teardown.h"
#include "botw/ghs_intrinsics.h"

extern "C" void fn_02c57924(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_02c57938(void* p, unsigned v) { *(unsigned*)((char*)p + 8) = v; }

extern "C" unsigned fn_02c57940(void* p) { return *(unsigned*)((char*)p + 12); }

extern "C" unsigned char fn_02c57948(void* p) { return *((unsigned char*)p + 16); }

extern "C" unsigned char data_101c6dc4[];

extern "C" void fn_0308e6d0(void*);

namespace {
struct Base {
    char unknown_0[12];
    void* vtable;
};

struct BaseDestructionTarget {
    const void* vtable;
    Base* base;
};
} // namespace

extern "C" void fn_02c5799c(void* object, unsigned flags) {
    __schedule_barrier();
    Base* base;

    if (object != 0) {
        base = static_cast<BaseDestructionTarget*>(object)->base;
        static_cast<BaseDestructionTarget*>(object)->vtable = data_101c6dc4;
        (*(int (**)(void*))((char*)base->vtable + 36))(base);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" int fn_02c57bf8(void* p) { return 4; }

extern "C" unsigned char data_10549fec[];

extern "C" void* fn_02c57c00() { return data_10549fec; }

extern "C" void* fn_02c57c0c() { return data_10549fec; }

extern "C" void* fn_02c57c18() { return data_10549fec; }

extern "C" int fn_02c57c24(void* p) { return -1; }

extern "C" int fn_02c57c2c(void* p) { return 4; }

extern "C" bool fn_02c57c44(void* p) { return true; }
