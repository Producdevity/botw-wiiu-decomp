#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10490064, data_10491100, data_101da2e8,
                            Pointer, data_1048999c, data_104899a0, data_101da2d8,
                            Pointer, data_10487130, data_10487158, data_101da2c8,
                            Token, data_10485ed4, data_10486d3c, data_101da2b8,
                            Token, data_10485ed0, data_10486d38, data_101da2a8);

extern "C" bool fn_02ce1a10(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
