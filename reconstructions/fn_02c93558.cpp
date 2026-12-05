#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048ff24, data_10490fc4, data_101cfa74,
                            Pointer, data_1048999c, data_104899a0, data_101cfa64,
                            Pointer, data_10487130, data_10487158, data_101cfa54,
                            Token, data_10485ed4, data_10486d3c, data_101cfa44,
                            Token, data_10485ed0, data_10486d38, data_101cfa34);

extern "C" bool fn_02c93558(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
