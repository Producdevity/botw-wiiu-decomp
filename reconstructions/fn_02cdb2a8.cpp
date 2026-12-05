#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1049003c, data_104910d8, data_101d9244,
                            Pointer, data_1048999c, data_104899a0, data_101d9234,
                            Pointer, data_10487130, data_10487158, data_101d9224,
                            Token, data_10485ed4, data_10486d3c, data_101d9214,
                            Token, data_10485ed0, data_10486d38, data_101d9204);

extern "C" bool fn_02cdb2a8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
