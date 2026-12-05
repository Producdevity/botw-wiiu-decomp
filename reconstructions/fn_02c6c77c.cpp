#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048fe88, data_10490efc, data_101c9e58,
                            Pointer, data_1048999c, data_104899a0, data_101c9e48,
                            Pointer, data_10487130, data_10487158, data_101c9e08,
                            Token, data_10485ed4, data_10486d3c, data_101c9df8,
                            Token, data_10485ed0, data_10486d38, data_101c9de8);

extern "C" bool fn_02c6c77c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
