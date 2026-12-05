#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10493be0, data_10493be4, data_1031a3b8,
                            Pointer, data_10485f00, data_10491374, data_1031a238,
                            Pointer, data_10485ef8, data_10491370, data_1031a218,
                            Pointer, data_10485ef4, data_10491324, data_10319fa0);

extern "C" bool fn_037b4b58(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
