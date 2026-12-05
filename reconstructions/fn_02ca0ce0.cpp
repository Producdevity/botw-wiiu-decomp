#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048ff64, data_10491004, data_101d1a74,
                            Pointer, data_1048999c, data_104899a0, data_101d1a64,
                            Pointer, data_10487130, data_10487158, data_101d1a54,
                            Token, data_10485ed4, data_10486d3c, data_101d1a44,
                            Token, data_10485ed0, data_10486d38, data_101d1a34);

extern "C" bool fn_02ca0ce0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
