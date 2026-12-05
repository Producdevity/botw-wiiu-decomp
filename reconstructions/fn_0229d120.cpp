#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10489560, data_10489564, data_1006f610,
                            Pointer, data_104894e0, data_104894e4, data_1006f600,
                            Pointer, data_10485ed4, data_10486d3c, data_1006f5f0,
                            Pointer, data_10485ed0, data_10486d38, data_1006f5e0);

extern "C" bool fn_0229d120(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
