#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048ff7c, data_1049101c, data_101d2360,
                            Pointer, data_1048999c, data_104899a0, data_101d2350,
                            Pointer, data_10487130, data_10487158, data_101d2340,
                            Token, data_10485ed4, data_10486d3c, data_101d2330,
                            Token, data_10485ed0, data_10486d38, data_101d2320);

extern "C" bool fn_02ca4138(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
