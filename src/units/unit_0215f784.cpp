#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_02175efc(void* object, unsigned flags);

extern "C" void fn_0215f36c(void* object, unsigned flags) {
    teardown::destroy<fn_02175efc, 0, 0>(object, flags);
}

extern "C" bool fn_0215f804(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0215f810(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0215f81c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0215f828(void* p) { return false; }

extern "C" bool fn_0215f830(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10487ec0, data_10487ec4, data_100317d8, Pointer,
                            data_10487eb8, data_10487ebc, data_100317c8, Pointer, data_10485ed4,
                            data_10486d3c, data_100317b8, Pointer, data_10485ed0, data_10486d38,
                            data_100317a8);

extern "C" bool fn_0215f8a4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
