#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048bc74, data_1048bc70, data_100e9238,
                            Pointer, data_1048bc6c, data_1048bc68, data_100e9228,
                            Pointer, data_10485ed8, data_10486e88, data_100e9218,
                            Pointer, data_10485ed0, data_10486d38, data_100e9208);

extern "C" bool fn_0259ddd8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
