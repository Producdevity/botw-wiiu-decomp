#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048fe50, data_10490ec4, data_101c869c,
                            Pointer, data_1048999c, data_104899a0, data_101c868c,
                            Pointer, data_10487130, data_10487158, data_101c867c,
                            Token, data_10485ed4, data_10486d3c, data_101c866c,
                            Token, data_10485ed0, data_10486d38, data_101c865c);

extern "C" bool fn_02c62020(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
