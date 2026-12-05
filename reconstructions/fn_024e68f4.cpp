#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048b3c0, data_1048b3c4, data_100ccb5c,
                            Pointer, data_1048b3b8, data_1048b3bc, data_100ccb4c,
                            Pointer, data_10485ed8, data_10486e88, data_100ccb3c,
                            Pointer, data_10485ed0, data_10486d38, data_100ccb2c);

extern "C" bool fn_024e68f4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
