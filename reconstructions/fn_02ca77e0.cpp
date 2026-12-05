#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048ff90, data_10491030, data_101d2bc8,
                            Pointer, data_1048999c, data_104899a0, data_101d2bb8,
                            Pointer, data_10487130, data_10487158, data_101d2ba8,
                            Token, data_10485ed4, data_10486d3c, data_101d2b98,
                            Token, data_10485ed0, data_10486d38, data_101d2b88);

extern "C" bool fn_02ca77e0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
