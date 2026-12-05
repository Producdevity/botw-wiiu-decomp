#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10490018, data_104910b8, data_101d8394,
                            Pointer, data_1048999c, data_104899a0, data_101d8384,
                            Pointer, data_10487130, data_10487158, data_101d8374,
                            Token, data_10485ed4, data_10486d3c, data_101d8364,
                            Token, data_10485ed0, data_10486d38, data_101d8354);

extern "C" bool fn_02cd43cc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
