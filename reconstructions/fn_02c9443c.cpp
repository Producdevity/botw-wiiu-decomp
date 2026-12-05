#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048ff2c, data_10490fcc, data_101cfd6c,
                            Pointer, data_1048999c, data_104899a0, data_101cfd5c,
                            Pointer, data_10487130, data_10487158, data_101cfd4c,
                            Token, data_10485ed4, data_10486d3c, data_101cfd3c,
                            Token, data_10485ed0, data_10486d38, data_101cfd2c);

extern "C" bool fn_02c9443c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
