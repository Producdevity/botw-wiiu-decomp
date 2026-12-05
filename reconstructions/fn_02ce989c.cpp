#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10490084, data_10491128, data_101db0f0,
                            Pointer, data_1048999c, data_104899a0, data_101db0e0,
                            Pointer, data_10487130, data_10487158, data_101db0d0,
                            Token, data_10485ed4, data_10486d3c, data_101db0c0,
                            Token, data_10485ed0, data_10486d38, data_101db0b0);

extern "C" bool fn_02ce989c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
