#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048ff68, data_10491008, data_101d1c10,
                            Pointer, data_1048999c, data_104899a0, data_101d1c00,
                            Pointer, data_10487130, data_10487158, data_101d1bd0,
                            Token, data_10485ed4, data_10486d3c, data_101d1bc0,
                            Token, data_10485ed0, data_10486d38, data_101d1bb0);

extern "C" bool fn_02ca15cc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
