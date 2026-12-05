#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048ff6c, data_1049100c, data_101d1da8,
                            Pointer, data_1048999c, data_104899a0, data_101d1d98,
                            Pointer, data_10487130, data_10487158, data_101d1d88,
                            Token, data_10485ed4, data_10486d3c, data_101d1d78,
                            Token, data_10485ed0, data_10486d38, data_101d1d68);

extern "C" bool fn_02ca2858(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
