#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048ffe0, data_10491080, data_101d6358,
                            Pointer, data_1048999c, data_104899a0, data_101d6348,
                            Pointer, data_10487130, data_10487158, data_101d6338,
                            Token, data_10485ed4, data_10486d3c, data_101d6328,
                            Token, data_10485ed0, data_10486d38, data_101d6318);

extern "C" bool fn_02cc1f04(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
