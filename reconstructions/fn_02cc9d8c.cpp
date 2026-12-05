#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048ffec, data_1049108c, data_101d6d60,
                            Pointer, data_1048999c, data_104899a0, data_101d6d50,
                            Pointer, data_10487130, data_10487158, data_101d6d30,
                            Token, data_10485ed4, data_10486d3c, data_101d6d20,
                            Token, data_10485ed0, data_10486d38, data_101d6d10);

extern "C" bool fn_02cc9d8c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
