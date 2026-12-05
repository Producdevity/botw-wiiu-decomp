#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10496694, data_10496698, data_1032ba50,
                            Pointer, data_10485f00, data_10491374, data_1032b960,
                            Pointer, data_10485ef8, data_10491370, data_1032b930,
                            Pointer, data_10485ef4, data_10491324, data_1032b8a8);

extern "C" bool fn_0388287c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
