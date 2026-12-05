#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048ff48, data_10490fe8, data_101d0c5c,
                            Pointer, data_1048999c, data_104899a0, data_101d0c4c,
                            Pointer, data_10487130, data_10487158, data_101d0c3c,
                            Token, data_10485ed4, data_10486d3c, data_101d0c2c,
                            Token, data_10485ed0, data_10486d38, data_101d0c1c);

extern "C" bool fn_02c9979c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
