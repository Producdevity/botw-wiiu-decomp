#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048b900, data_1048b904, data_100de4d0,
                            Pointer, data_1048b8f0, data_1048b8f4, data_100de4c0,
                            Pointer, data_10485ed8, data_10486e88, data_100de4b0,
                            Pointer, data_10485ed0, data_10486d38, data_100de4a0);

extern "C" bool fn_02559f8c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
