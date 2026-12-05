#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_02175efc(void* object, unsigned flags);

extern "C" void fn_0217547c(void* object, unsigned flags) {
    teardown::destroy<fn_02175efc, 0, 0>(object, flags);
}

extern "C" bool fn_02175a6c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<2>(owner, output, key);
}

extern "C" bool fn_02175ab0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02175abc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02175ac8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02175ad4(void* p) { return false; }

extern "C" bool fn_02175adc(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10488088, data_1048808c, data_10035ff0, Pointer,
                            data_10487eb8, data_10487ebc, data_10035fe0, Pointer, data_10485ed4,
                            data_10486d3c, data_10035fd0, Pointer, data_10485ed0, data_10486d38,
                            data_10035fc0);

extern "C" bool fn_02175ce0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
