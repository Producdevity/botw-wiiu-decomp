#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048fed0, data_10490f74, data_101cd180,
                            Pointer, data_1048999c, data_104899a0, data_101cd170,
                            Pointer, data_10487130, data_10487158, data_101cd150,
                            Token, data_10485ed4, data_10486d3c, data_101cd140,
                            Token, data_10485ed0, data_10486d38, data_101cd130);

extern "C" bool fn_02c83740(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
