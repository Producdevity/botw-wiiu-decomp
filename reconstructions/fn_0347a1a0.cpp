#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10493c7c, data_10493c78, data_102c959c,
                            Pointer, data_10485f00, data_10491374, data_102c957c,
                            Pointer, data_10485ef8, data_10491370, data_102c955c,
                            Pointer, data_10485ef4, data_10491324, data_102c94d4);

extern "C" bool fn_0347a1a0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
