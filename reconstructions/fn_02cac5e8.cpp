#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048ffa0, data_10491040, data_101d329c,
                            Pointer, data_1048999c, data_104899a0, data_101d328c,
                            Pointer, data_10487130, data_10487158, data_101d326c,
                            Token, data_10485ed4, data_10486d3c, data_101d325c,
                            Token, data_10485ed0, data_10486d38, data_101d324c);

extern "C" bool fn_02cac5e8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
