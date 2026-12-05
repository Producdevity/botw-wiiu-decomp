#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10489568, data_1048956c, data_1006eba0,
                            Pointer, data_10489560, data_10489564, data_1006eb90,
                            Pointer, data_104894e0, data_104894e4, data_1006eb80,
                            Token, data_10485ed4, data_10486d3c, data_1006eb70,
                            Token, data_10485ed0, data_10486d38, data_1006eb60);

extern "C" bool fn_0229a6e8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
