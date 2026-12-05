#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10488214, data_10488218, data_1003a830,
                            Pointer, data_10486efc, data_10486f00, data_1003a820,
                            Pointer, data_10485ed4, data_10486d3c, data_1003a810,
                            Pointer, data_10485ed0, data_10486d38, data_1003a800);

extern "C" bool fn_0218e510(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
