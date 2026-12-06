#include "botw/ghs_intrinsics.h"

extern "C" void* fn_02b30d8c(void* p) { return (char*)p + 16; }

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

extern "C" void fn_02b30d94(void* object, unsigned flags) { destroy(object, flags); }

typedef unsigned char u8;

extern "C" void fn_02b30fbc(void*, void*);

extern "C" void fn_02b31208(void*);

namespace {
struct CachedValueOwner {
    char unknown_0[0x30];
    u8 initialised;
    char unknown_31[0x1F];
    u8 value;
};
} // namespace

extern "C" void fn_02b31380(void* object, u8 value) {
    if (static_cast<CachedValueOwner*>(object)->initialised == 0 ||
        static_cast<CachedValueOwner*>(object)->value != value) {
        static_cast<CachedValueOwner*>(object)->value = value;
        static_cast<CachedValueOwner*>(object)->initialised = 1;
        fn_02b30fbc(object, (void*)value);
        fn_02b31208(object);
    }
}

extern "C" unsigned data_1050aa20;

extern "C" float data_1050aa24;

extern "C" float data_1050aa28;

extern "C" unsigned data_1050aa2c;

extern "C" const float data_101acbe8;

extern "C" const float data_101acbec;

extern "C" void fn_02b316dc() {
    data_1050aa20 = 0;
    data_1050aa24 = data_101acbe8;
    data_1050aa28 = data_101acbec;
    data_1050aa2c = 0x8004efu;
}
