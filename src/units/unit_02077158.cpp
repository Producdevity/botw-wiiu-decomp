#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_02172674(void* object, unsigned flags);

extern "C" void fn_02076f8c(void* object, unsigned flags) {
    teardown::destroy<fn_02172674, 0, 0>(object, flags);
}

extern "C" bool fn_020771ac(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_020771b8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_020771c4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_020771d0(void*) { return false; }

extern "C" bool fn_020771d8(void*) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10486eec, data_10486ef0, data_1000d20c, Pointer,
                            data_10486ee4, data_10486ee8, data_1000d1fc, Pointer, data_10485ed4,
                            data_10486d3c, data_1000d1ec, Pointer, data_10485ed0, data_10486d38,
                            data_1000d1dc);

extern "C" bool fn_0207724c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
