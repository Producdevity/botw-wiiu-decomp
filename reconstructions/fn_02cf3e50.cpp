#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_104900ac, data_10491150, data_101dc97c,
                            Pointer, data_1048999c, data_104899a0, data_101dc96c,
                            Pointer, data_10487130, data_10487158, data_101dc95c,
                            Token, data_10485ed4, data_10486d3c, data_101dc94c,
                            Token, data_10485ed0, data_10486d38, data_101dc93c);

extern "C" bool fn_02cf3e50(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
