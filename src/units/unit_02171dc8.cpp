#include "botw/ghs_intrinsics.h"
#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_02b61568(void*, unsigned);

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_030eb73c(void*, unsigned);

namespace {
inline void destroy(void* object, unsigned flags) {
    __schedule_barrier();
    if (object != 0) {
        fn_02b61568((char*)object + 0x18, 2U);
        fn_030eb73c((char*)object + 4, 2U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}
} // namespace

extern "C" void fn_02171c2c(void* object, unsigned flags) { destroy(object, flags); }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02175ddc(void*, const void*);

extern "C" unsigned char data_1003559c[];

extern "C" void* fn_02171c8c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(128);
        if (!storage)
            return storage;
    }
    fn_02175ddc(storage, arg);
    *(const void**)((char*)storage + 12) = data_1003559c;
    return storage;
}

extern "C" void fn_02175efc(void* object, unsigned flags);

extern "C" void fn_02171cf0(void* object, unsigned flags) {
    teardown::destroy<fn_02175efc, 0, 0>(object, flags);
}

extern "C" bool fn_02171e1c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02171e28(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02171e34(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02171e40(void* p) { return false; }

extern "C" bool fn_02171e48(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10488058, data_1048805c, data_10035584, Pointer,
                            data_10487eb8, data_10487ebc, data_10035574, Pointer, data_10485ed4,
                            data_10486d3c, data_10035564, Pointer, data_10485ed0, data_10486d38,
                            data_10035554);

extern "C" bool fn_02171ebc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
