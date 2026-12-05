#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048bb20, data_1048bb24, data_100e4b74,
                            Pointer, data_1048bb18, data_1048bb1c, data_100e4b64,
                            Pointer, data_10485ed8, data_10486e88, data_100e4b54,
                            Pointer, data_10485ed0, data_10486d38, data_100e4b44);

extern "C" bool fn_025828d0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
