#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048fea4, data_10490f20, data_101cb0a8,
                            Pointer, data_1048999c, data_104899a0, data_101cb098,
                            Pointer, data_10487130, data_10487158, data_101cb088,
                            Token, data_10485ed4, data_10486d3c, data_101cb078,
                            Token, data_10485ed0, data_10486d38, data_101cb068);

extern "C" bool fn_02c73f88(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
