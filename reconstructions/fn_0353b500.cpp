#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_104947c4, data_104947c8, data_102db184,
                            Pointer, data_10485f00, data_10491374, data_102db12c,
                            Pointer, data_10485ef8, data_10491370, data_102db0fc,
                            Pointer, data_10485ef4, data_10491324, data_102db074);

extern "C" bool fn_0353b500(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
