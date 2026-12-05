#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048a8f4, data_1048a8f0, data_100a7c80,
                            Pointer, data_1048998c, data_10489990, data_100a7c70,
                            Pointer, data_10489984, data_10489988, data_100a7c60,
                            Token, data_10485ed4, data_10486d3c, data_100a7c50,
                            Token, data_10485ed0, data_10486d38, data_100a7c40);

extern "C" bool fn_023edaa8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
