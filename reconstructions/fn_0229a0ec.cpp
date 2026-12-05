#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10489558, data_1048955c, data_1006e8e8,
                            Pointer, data_104894e0, data_104894e4, data_1006e8d8,
                            Pointer, data_10485ed4, data_10486d3c, data_1006e8c8,
                            Pointer, data_10485ed0, data_10486d38, data_1006e8b8);

extern "C" bool fn_0229a0ec(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
