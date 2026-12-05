#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10495e30, data_10495e34, data_1030c130,
                            Pointer, data_10485f00, data_10491374, data_1030bef8,
                            Pointer, data_10485ef8, data_10491370, data_1030bed8,
                            Pointer, data_10485ef4, data_10491324, data_1030bcc0);

extern "C" bool fn_037234a4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
