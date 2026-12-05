#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048ff88, data_10491028, data_101d2870,
                            Pointer, data_1048999c, data_104899a0, data_101d2860,
                            Pointer, data_10487130, data_10487158, data_101d2850,
                            Token, data_10485ed4, data_10486d3c, data_101d2840,
                            Token, data_10485ed0, data_10486d38, data_101d2830);

extern "C" bool fn_02ca68d8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
