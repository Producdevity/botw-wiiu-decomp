#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_104900a4, data_10491148, data_101dc368,
                            Pointer, data_1048999c, data_104899a0, data_101dc358,
                            Pointer, data_10487130, data_10487158, data_101dc348,
                            Token, data_10485ed4, data_10486d3c, data_101dc338,
                            Token, data_10485ed0, data_10486d38, data_101dc328);

extern "C" bool fn_02cf0af8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
