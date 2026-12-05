#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_104872f4, data_104872f8, data_10081720,
                            Pointer, data_10486f4c, data_10486f50, data_10081710,
                            Pointer, data_10485ed4, data_10486d3c, data_10081700,
                            Pointer, data_10485ed0, data_10486d38, data_100816f0);

extern "C" bool fn_0230bea0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
