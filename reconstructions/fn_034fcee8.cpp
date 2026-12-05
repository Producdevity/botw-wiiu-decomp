#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10493be8, data_10493bec, data_102d0c24,
                            Pointer, data_10485f00, data_10491374, data_102d0c04,
                            Pointer, data_10485ef8, data_10491370, data_102d0bd4,
                            Pointer, data_10485ef4, data_10491324, data_102d0ae4);

extern "C" bool fn_034fcee8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
