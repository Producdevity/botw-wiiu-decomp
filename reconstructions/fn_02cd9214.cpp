#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10490034, data_104910d0, data_101d8e00,
                            Pointer, data_1048999c, data_104899a0, data_101d8df0,
                            Pointer, data_10487130, data_10487158, data_101d8de0,
                            Token, data_10485ed4, data_10486d3c, data_101d8dd0,
                            Token, data_10485ed0, data_10486d38, data_101d8dc0);

extern "C" bool fn_02cd9214(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
