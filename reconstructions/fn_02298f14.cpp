#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_104894e8, data_104894ec, data_1006e3f0,
                            Pointer, data_104894e0, data_104894e4, data_1006e3e0,
                            Pointer, data_10485ed4, data_10486d3c, data_1006e3d0,
                            Pointer, data_10485ed0, data_10486d38, data_1006e3c0);

extern "C" bool fn_02298f14(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
