#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048fef8, data_10490f98, data_101ce38c,
                            Pointer, data_1048999c, data_104899a0, data_101ce37c,
                            Pointer, data_10487130, data_10487158, data_101ce33c,
                            Token, data_10485ed4, data_10486d3c, data_101ce32c,
                            Token, data_10485ed0, data_10486d38, data_101ce31c);

extern "C" bool fn_02c8b00c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
