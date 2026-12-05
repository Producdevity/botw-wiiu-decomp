#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048fee4, data_10490f88, data_101cda08,
                            Pointer, data_1048999c, data_104899a0, data_101cd9f8,
                            Pointer, data_10487130, data_10487158, data_101cd9e8,
                            Token, data_10485ed4, data_10486d3c, data_101cd9d8,
                            Token, data_10485ed0, data_10486d38, data_101cd9c8);

extern "C" bool fn_02c8702c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
