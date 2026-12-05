#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_029bed54(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_029bf3b0(void* object) {
    *(unsigned char*)((char*)object + 108) = 0;
    *(unsigned char*)((char*)object + 109) = 0;
}

extern "C" bool fn_029bff28(void* p) { return false; }

extern "C" bool fn_029bff30(void* p) { return false; }

extern "C" bool fn_029bff3c(void* p) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3_IS(Chain, Pointer, data_1048eebc, data_1048eeb8, data_1017c92c, Pointer,
                               data_1048eeb4, data_1048eeb0, data_1017c93c, Pointer, data_10485ecc,
                               data_10487120, data_1017c91c);

extern "C" bool fn_029bffe0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
