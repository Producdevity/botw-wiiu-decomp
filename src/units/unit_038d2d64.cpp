#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_038d2c4c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10493c74, data_10493c80, data_10332840, Pointer,
                            data_10485f08, data_1048b0d8, data_10332830, Pointer, data_10485eec,
                            data_104868ec, data_10332820, Pointer, data_10485ee8, data_10486a8c,
                            data_10332810);

extern "C" bool fn_038d2c60(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" bool fn_038d2d5c(void* p) { return true; }
