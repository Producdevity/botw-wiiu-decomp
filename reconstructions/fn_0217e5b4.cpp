#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_104880c8, data_104880cc, data_100378d0,
                            Pointer, data_104880c0, data_104880c4, data_100378c0,
                            Pointer, data_10485ed4, data_10486d3c, data_100378b0,
                            Pointer, data_10485ed0, data_10486d38, data_100378a0);

extern "C" bool fn_0217e5b4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
