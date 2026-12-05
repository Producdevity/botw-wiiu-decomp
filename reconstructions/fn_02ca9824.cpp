#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048ff9c, data_1049103c, data_101d30b8,
                            Pointer, data_1048999c, data_104899a0, data_101d30a8,
                            Pointer, data_10487130, data_10487158, data_101d3098,
                            Token, data_10485ed4, data_10486d3c, data_101d3088,
                            Token, data_10485ed0, data_10486d38, data_101d3078);

extern "C" bool fn_02ca9824(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
