#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10495414, data_10495418, data_102e6d9c,
                            Pointer, data_10485f00, data_10491374, data_102e6c4c,
                            Pointer, data_10485ef8, data_10491370, data_102e6c2c,
                            Pointer, data_10485ef4, data_10491324, data_102e6ba4);

extern "C" bool fn_03594e8c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
