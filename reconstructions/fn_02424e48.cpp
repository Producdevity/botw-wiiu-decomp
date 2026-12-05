#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048ac44, data_1048ac48, data_100b1400,
                            Pointer, data_10487388, data_10487384, data_100b13f0,
                            Pointer, data_10487130, data_10487158, data_100b13e0,
                            Token, data_10485ed4, data_10486d3c, data_100b13d0,
                            Token, data_10485ed0, data_10486d38, data_100b13c0);

extern "C" bool fn_02424e48(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
