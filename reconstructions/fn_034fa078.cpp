#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10493fa4, data_10493fa8, data_102d0500,
                            Pointer, data_10485f00, data_10491374, data_102d0338,
                            Pointer, data_10485ef8, data_10491370, data_102d0318,
                            Pointer, data_10485ef4, data_10491324, data_102d0238);

extern "C" bool fn_034fa078(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
