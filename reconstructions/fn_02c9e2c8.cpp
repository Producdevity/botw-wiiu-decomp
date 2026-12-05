#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048ff58, data_10490ff8, data_101d12e0,
                            Pointer, data_1048999c, data_104899a0, data_101d12d0,
                            Pointer, data_10487130, data_10487158, data_101d12c0,
                            Token, data_10485ed4, data_10486d3c, data_101d12b0,
                            Token, data_10485ed0, data_10486d38, data_101d12a0);

extern "C" bool fn_02c9e2c8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
