#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10490024, data_104910c4, data_101d8900,
                            Pointer, data_1048999c, data_104899a0, data_101d88f0,
                            Pointer, data_10487130, data_10487158, data_101d88e0,
                            Token, data_10485ed4, data_10486d3c, data_101d88d0,
                            Token, data_10485ed0, data_10486d38, data_101d88c0);

extern "C" bool fn_02cd6258(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
