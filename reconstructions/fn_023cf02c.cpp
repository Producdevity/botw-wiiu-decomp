#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048a74c, data_1048a750, data_100a2c24,
                            Pointer, data_1048a70c, data_1048a710, data_100a2c14,
                            Pointer, data_1048a704, data_1048a708, data_100a2c04,
                            Token, data_10485ed4, data_10486d3c, data_100a2bf4,
                            Token, data_10485ed0, data_10486d38, data_100a2be4);

extern "C" bool fn_023cf02c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
