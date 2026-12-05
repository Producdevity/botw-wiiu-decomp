#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048fe84, data_10490ef8, data_101c9c7c,
                            Pointer, data_1048999c, data_104899a0, data_101c9c6c,
                            Pointer, data_10487130, data_10487158, data_101c9c2c,
                            Token, data_10485ed4, data_10486d3c, data_101c9c1c,
                            Token, data_10485ed0, data_10486d38, data_101c9c0c);

extern "C" bool fn_02c6aca4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
