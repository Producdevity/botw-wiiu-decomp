#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10490004, data_104910a4, data_101d7b28,
                            Pointer, data_1048999c, data_104899a0, data_101d7b18,
                            Pointer, data_10487130, data_10487158, data_101d7ae8,
                            Token, data_10485ed4, data_10486d3c, data_101d7ad8,
                            Token, data_10485ed0, data_10486d38, data_101d7ac8);

extern "C" bool fn_02cd1a58(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
