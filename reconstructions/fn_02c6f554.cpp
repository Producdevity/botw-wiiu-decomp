#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048fe94, data_10490f08, data_101ca540,
                            Pointer, data_1048999c, data_104899a0, data_101ca530,
                            Pointer, data_10487130, data_10487158, data_101ca4f0,
                            Token, data_10485ed4, data_10486d3c, data_101ca4e0,
                            Token, data_10485ed0, data_10486d38, data_101ca4d0);

extern "C" bool fn_02c6f554(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
