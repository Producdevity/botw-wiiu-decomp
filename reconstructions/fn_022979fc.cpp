#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN8(Chain,
                            Token, data_10489538, data_1048953c, data_1006df0c,
                            Token, data_10489528, data_1048952c, data_1006defc,
                            Token, data_104894f8, data_104894fc, data_1006ded4,
                            Token, data_104894f0, data_104894f4, data_1006dec4,
                            Token, data_104894e8, data_104894ec, data_1006deb4,
                            Token, data_104894e0, data_104894e4, data_1006dea4,
                            Pointer, data_10485ed4, data_10486d3c, data_1006de94,
                            Token, data_10485ed0, data_10486d38, data_1006de84);

extern "C" bool fn_022979fc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
