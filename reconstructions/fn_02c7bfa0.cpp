#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048feb8, data_10490f54, data_101cc2bc,
                            Pointer, data_1048999c, data_104899a0, data_101cc2ac,
                            Pointer, data_10487130, data_10487158, data_101cc29c,
                            Token, data_10485ed4, data_10486d3c, data_101cc28c,
                            Token, data_10485ed0, data_10486d38, data_101cc27c);

extern "C" bool fn_02c7bfa0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
