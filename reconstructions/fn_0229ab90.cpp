#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10489570, data_10489574, data_1006ecf8,
                            Pointer, data_104894e0, data_104894e4, data_1006ecd0,
                            Pointer, data_10485ed4, data_10486d3c, data_1006ecc0,
                            Pointer, data_10485ed0, data_10486d38, data_1006ecb0);

extern "C" bool fn_0229ab90(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
