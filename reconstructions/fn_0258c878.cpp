#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048bbe8, data_1048bbec, data_100e6f6c,
                            Pointer, data_1048b6fc, data_1048b700, data_100e6f5c,
                            Pointer, data_10485ed8, data_10486e88, data_100e6f4c,
                            Pointer, data_10485ed0, data_10486d38, data_100e6f3c);

extern "C" bool fn_0258c878(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
