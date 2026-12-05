#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048fe8c, data_10490f00, data_101ca0b4,
                            Pointer, data_1048999c, data_104899a0, data_101ca0a4,
                            Pointer, data_10487130, data_10487158, data_101ca064,
                            Token, data_10485ed4, data_10486d3c, data_101ca054,
                            Token, data_10485ed0, data_10486d38, data_101ca044);

extern "C" bool fn_02c6d348(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
