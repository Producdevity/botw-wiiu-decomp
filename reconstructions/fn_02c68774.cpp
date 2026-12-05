#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048fe78, data_10490eec, data_101c9718,
                            Pointer, data_1048999c, data_104899a0, data_101c9708,
                            Pointer, data_10487130, data_10487158, data_101c96f8,
                            Token, data_10485ed4, data_10486d3c, data_101c96e8,
                            Token, data_10485ed0, data_10486d38, data_101c96d8);

extern "C" bool fn_02c68774(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
