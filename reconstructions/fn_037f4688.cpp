#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10493be8, data_10493bec, data_1031f9fc,
                            Pointer, data_10485f00, data_10491374, data_1031f694,
                            Pointer, data_10485ef8, data_10491370, data_1031f5cc,
                            Pointer, data_10485ef4, data_10491324, data_1031f524);

extern "C" bool fn_037f4688(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
