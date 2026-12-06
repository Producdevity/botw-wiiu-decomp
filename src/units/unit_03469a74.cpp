#include "botw/ghs_intrinsics.h"

extern "C" void fn_03479bd8(void*, void*);

extern "C" void* data_1046fe50;

namespace {
struct ResourceReleaseTarget {
    char unknown_0[0x294];
    void* resource;
};
} // namespace

extern "C" void fn_034666c4(void* object) {
    ResourceReleaseTarget* self;
    void* resource;

    self = static_cast<ResourceReleaseTarget*>(object);
    resource = self->resource;
    if (resource != 0) {
        fn_03479bd8(data_1046fe50, resource);
        self->resource = 0;
    }
}

extern "C" void fn_03467784(void* object, float x) {
    *(float*)(*(char**)(*(char**)((char*)object + 8) + 80) + 24) = x;
}

extern "C" void fn_03467794(void* object, float x) {
    *(float*)(*(char**)(*(char**)((char*)object + 8) + 80) + 20) = x;
}

extern "C" void fn_034677a4(void* object, int value) {
    *(int*)(*(char**)((char*)object + 8) + 300) = value;
}

inline bool store_conditional(volatile void* value, unsigned desired) {
    return __STWCX(value, 0, desired) != 0;
}

extern "C" void fn_03467dbc(unsigned char* object) {
    for (;;) {
        volatile unsigned* value = reinterpret_cast<volatile unsigned*>(object + 468);
        unsigned old = __LWARX(value, 0);
        __DCBST(value, 0);
        if (store_conditional(value, old | 0x4000))
            return;
    }
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_03469bc8(void* storage) {
    if (!storage)
        return fn_0308e578(12);
    return storage;
}
