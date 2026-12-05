#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048fe54, data_10490ec8, data_101c8878,
                            Pointer, data_1048999c, data_104899a0, data_101c8868,
                            Pointer, data_10487130, data_10487158, data_101c8838,
                            Token, data_10485ed4, data_10486d3c, data_101c8828,
                            Token, data_10485ed0, data_10486d38, data_101c8818);

extern "C" bool fn_02c63880(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
