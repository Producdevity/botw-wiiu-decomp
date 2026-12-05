#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048fea8, data_10490f24, data_101cb2a8,
                            Pointer, data_1048999c, data_104899a0, data_101cb298,
                            Pointer, data_10487130, data_10487158, data_101cb220,
                            Token, data_10485ed4, data_10486d3c, data_101cb210,
                            Token, data_10485ed0, data_10486d38, data_101cb200);

extern "C" bool fn_02c75910(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
