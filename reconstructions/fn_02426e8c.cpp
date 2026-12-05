#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048ac54, data_1048ac58, data_100b19a4,
                            Pointer, data_1048729c, data_104872a0, data_100b1994,
                            Pointer, data_10487130, data_10487158, data_100b195c,
                            Token, data_10485ed4, data_10486d3c, data_100b194c,
                            Token, data_10485ed0, data_10486d38, data_100b193c);

extern "C" bool fn_02426e8c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
