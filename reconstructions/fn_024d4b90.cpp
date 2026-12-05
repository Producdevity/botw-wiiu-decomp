#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048b2bc, data_1048b2c0, data_100c9fe0,
                            Pointer, data_1048b2b4, data_1048b2b8, data_100c9fd0,
                            Pointer, data_10485ed8, data_10486e88, data_100c9fc0,
                            Pointer, data_10485ed0, data_10486d38, data_100c9fb0);

extern "C" bool fn_024d4b90(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
