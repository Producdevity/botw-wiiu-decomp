#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048ffe4, data_10491084, data_101d6558,
                            Pointer, data_1048999c, data_104899a0, data_101d6548,
                            Pointer, data_10487130, data_10487158, data_101d64d0,
                            Token, data_10485ed4, data_10486d3c, data_101d64c0,
                            Token, data_10485ed0, data_10486d38, data_101d64b0);

extern "C" bool fn_02cc2734(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
