#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_02175efc(void* object, unsigned flags);

extern "C" void fn_02173f14(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_02175efc, 0, 0>(object, release_flags);
}

extern "C" void fn_02174048(void* object, unsigned flags) {
    teardown::destroy<fn_02175efc, 0, 0>(object, flags);
}

extern "C" bool fn_02174924(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02174930(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0217493c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02174948(void* p) { return false; }

extern "C" bool fn_02174950(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10488078, data_1048807c, data_10035c4c, Pointer,
                            data_10487eb8, data_10487ebc, data_10035c3c, Pointer, data_10485ed4,
                            data_10486d3c, data_10035c2c, Pointer, data_10485ed0, data_10486d38,
                            data_10035c1c);

extern "C" bool fn_021749c4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
