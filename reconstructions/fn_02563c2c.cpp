#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048ba08, data_1048ba0c, data_100e09ec,
                            Pointer, data_1048b804, data_1048b808, data_100e09dc,
                            Pointer, data_10485ed8, data_10486e88, data_100e09cc,
                            Pointer, data_10485ed0, data_10486d38, data_100e09bc);

extern "C" bool fn_02563c2c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
