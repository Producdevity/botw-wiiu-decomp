#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1049001c, data_104910bc, data_101d8524,
                            Pointer, data_1048999c, data_104899a0, data_101d8514,
                            Pointer, data_10487130, data_10487158, data_101d8504,
                            Token, data_10485ed4, data_10486d3c, data_101d84f4,
                            Token, data_10485ed0, data_10486d38, data_101d84e4);

extern "C" bool fn_02cd4920(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
