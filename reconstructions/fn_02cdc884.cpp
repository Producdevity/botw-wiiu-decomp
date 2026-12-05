#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10490044, data_104910e0, data_101d95cc,
                            Pointer, data_1048999c, data_104899a0, data_101d95bc,
                            Pointer, data_10487130, data_10487158, data_101d957c,
                            Token, data_10485ed4, data_10486d3c, data_101d956c,
                            Token, data_10485ed0, data_10486d38, data_101d955c);

extern "C" bool fn_02cdc884(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
