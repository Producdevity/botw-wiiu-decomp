#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048ff54, data_10490ff4, data_101d116c,
                            Pointer, data_1048999c, data_104899a0, data_101d115c,
                            Pointer, data_10487130, data_10487158, data_101d114c,
                            Token, data_10485ed4, data_10486d3c, data_101d113c,
                            Token, data_10485ed0, data_10486d38, data_101d112c);

extern "C" bool fn_02c9cd58(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
