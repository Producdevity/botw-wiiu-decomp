#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048a6d4, data_1048a6d8, data_100a0a00,
                            Pointer, data_10487388, data_10487384, data_100a09f0,
                            Pointer, data_10487130, data_10487158, data_100a09e0,
                            Token, data_10485ed4, data_10486d3c, data_100a09d0,
                            Token, data_10485ed0, data_10486d38, data_100a09c0);

extern "C" bool fn_023c00a4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
