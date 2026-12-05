#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_104966b0, data_104966b4, data_1032d0f0,
                            Pointer, data_10485f00, data_10491374, data_1032d0a0,
                            Pointer, data_10485ef8, data_10491370, data_1032d080,
                            Pointer, data_10485ef4, data_10491324, data_1032cff8);

extern "C" bool fn_0388b690(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
