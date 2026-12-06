#include "botw/ghs_intrinsics.h"

extern "C" bool fn_03b93c28(void* p) { return false; }

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct ZeroedWord {
    unsigned value;
};
} // namespace

extern "C" void* fn_03b93c34(void* storage) {
    if (!storage) {
        storage = fn_0308e578(sizeof(ZeroedWord));
        if (!storage)
            return storage;
    }
    static_cast<ZeroedWord*>(storage)->value = 0;
    return storage;
}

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

extern "C" void fn_03b93c70(void* object, unsigned flags) { destroy(object, flags); }
