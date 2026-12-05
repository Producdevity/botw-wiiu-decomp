#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10490014, data_104910b4, data_101d8204,
                            Pointer, data_1048999c, data_104899a0, data_101d81f4,
                            Pointer, data_10487130, data_10487158, data_101d81e4,
                            Token, data_10485ed4, data_10486d3c, data_101d81d4,
                            Token, data_10485ed0, data_10486d38, data_101d81c4);

extern "C" bool fn_02cd3c64(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
