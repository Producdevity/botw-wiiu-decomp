#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10489510, data_10489514, data_1006d6c8,
                            Pointer, data_104894e0, data_104894e4, data_1006d6b8,
                            Pointer, data_10485ed4, data_10486d3c, data_1006d6a8,
                            Pointer, data_10485ed0, data_10486d38, data_1006d698);

extern "C" bool fn_02295ff8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
