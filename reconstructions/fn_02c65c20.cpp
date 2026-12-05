#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048fe64, data_10490ed8, data_101c90a8,
                            Pointer, data_1048999c, data_104899a0, data_101c9098,
                            Pointer, data_10487130, data_10487158, data_101c9088,
                            Token, data_10485ed4, data_10486d3c, data_101c9078,
                            Token, data_10485ed0, data_10486d38, data_101c9068);

extern "C" bool fn_02c65c20(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
