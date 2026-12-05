#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10493bf8, data_10493bfc, data_102c149c,
                            Pointer, data_10485f00, data_10491374, data_102c110c,
                            Pointer, data_10485ef8, data_10491370, data_102c10ec,
                            Pointer, data_10485ef4, data_10491324, data_102c0e84);

extern "C" bool fn_0341cb14(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
