#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048ff00, data_10490fa0, data_101ce6cc,
                            Pointer, data_1048999c, data_104899a0, data_101ce6bc,
                            Pointer, data_10487130, data_10487158, data_101ce6ac,
                            Token, data_10485ed4, data_10486d3c, data_101ce69c,
                            Token, data_10485ed0, data_10486d38, data_101ce68c);

extern "C" bool fn_02c8ca8c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
