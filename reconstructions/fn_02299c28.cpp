#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN8(Chain,
                            Token, data_10489550, data_10489554, data_1006e798,
                            Token, data_10489528, data_1048952c, data_1006e758,
                            Token, data_104894f8, data_104894fc, data_1006e730,
                            Token, data_104894f0, data_104894f4, data_1006e720,
                            Token, data_104894e8, data_104894ec, data_1006e710,
                            Token, data_104894e0, data_104894e4, data_1006e700,
                            Pointer, data_10485ed4, data_10486d3c, data_1006e6f0,
                            Token, data_10485ed0, data_10486d38, data_1006e6e0);

extern "C" bool fn_02299c28(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
