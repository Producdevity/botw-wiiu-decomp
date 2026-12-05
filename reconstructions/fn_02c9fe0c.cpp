#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048ff5c, data_10490ffc, data_101d1514,
                            Pointer, data_1048999c, data_104899a0, data_101d1504,
                            Pointer, data_10487130, data_10487158, data_101d14e4,
                            Token, data_10485ed4, data_10486d3c, data_101d14d4,
                            Token, data_10485ed0, data_10486d38, data_101d14c4);

extern "C" bool fn_02c9fe0c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
