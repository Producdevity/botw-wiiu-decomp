#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048fe80, data_10490ef4, data_101c9ac0,
                            Pointer, data_1048999c, data_104899a0, data_101c9ab0,
                            Pointer, data_10487130, data_10487158, data_101c9aa0,
                            Token, data_10485ed4, data_10486d3c, data_101c9a90,
                            Token, data_10485ed0, data_10486d38, data_101c9a80);

extern "C" bool fn_02c6a17c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
