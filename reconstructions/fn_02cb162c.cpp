#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048ffb0, data_10491050, data_101d41b8,
                            Pointer, data_1048999c, data_104899a0, data_101d41a8,
                            Pointer, data_10487130, data_10487158, data_101d4198,
                            Token, data_10485ed4, data_10486d3c, data_101d4188,
                            Token, data_10485ed0, data_10486d38, data_101d4178);

extern "C" bool fn_02cb162c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
