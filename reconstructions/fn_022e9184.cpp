#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_104899c0, data_104899bc, data_1007a5f4,
                            Pointer, data_10489210, data_1048920c, data_1007a5e4,
                            Pointer, data_10487130, data_10487158, data_1007a5d4,
                            Token, data_10485ed4, data_10486d3c, data_1007a5c4,
                            Token, data_10485ed0, data_10486d38, data_1007a5b4);

extern "C" bool fn_022e9184(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
