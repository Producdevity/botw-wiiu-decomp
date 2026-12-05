#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10488dc4, data_10488dc8, data_1005962c,
                            Pointer, data_10488b68, data_10488b6c, data_1005961c,
                            Pointer, data_10485ed4, data_10486d3c, data_1005960c,
                            Pointer, data_10485ed0, data_10486d38, data_100595fc);

extern "C" bool fn_0221fce0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
