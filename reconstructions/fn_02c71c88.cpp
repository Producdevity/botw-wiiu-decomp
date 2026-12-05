#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048fe9c, data_10490f10, data_101ca9e8,
                            Pointer, data_1048999c, data_104899a0, data_101ca9d8,
                            Pointer, data_10487130, data_10487158, data_101ca998,
                            Token, data_10485ed4, data_10486d3c, data_101ca988,
                            Token, data_10485ed0, data_10486d38, data_101ca978);

extern "C" bool fn_02c71c88(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
