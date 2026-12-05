#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10491378, data_1049137c, data_101e9e20,
                            Pointer, data_10485f00, data_10491374, data_101e9c00,
                            Pointer, data_10485ef8, data_10491370, data_101e9be0,
                            Pointer, data_10485ef4, data_10491324, data_101e9a00);

extern "C" bool fn_02db5758(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
