#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_104894f0, data_104894f4, data_1006ea50,
                            Pointer, data_104894e8, data_104894ec, data_1006ea40,
                            Pointer, data_104894e0, data_104894e4, data_1006ea30,
                            Token, data_10485ed4, data_10486d3c, data_1006ea20,
                            Token, data_10485ed0, data_10486d38, data_1006ea10);

extern "C" bool fn_0229a3c8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
