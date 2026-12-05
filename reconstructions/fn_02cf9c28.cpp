#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_104900cc, data_10491170, data_101dd674,
                            Pointer, data_1048999c, data_104899a0, data_101dd664,
                            Pointer, data_10487130, data_10487158, data_101dd654,
                            Token, data_10485ed4, data_10486d3c, data_101dd644,
                            Token, data_10485ed0, data_10486d38, data_101dd634);

extern "C" bool fn_02cf9c28(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
