#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048fe58, data_10490ecc, data_101c8ab8,
                            Pointer, data_1048999c, data_104899a0, data_101c8aa8,
                            Pointer, data_10487130, data_10487158, data_101c8a98,
                            Token, data_10485ed4, data_10486d3c, data_101c8a88,
                            Token, data_10485ed0, data_10486d38, data_101c8a78);

extern "C" bool fn_02c64170(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
