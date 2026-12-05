#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10488db8, data_10488db4, data_100592dc,
                            Pointer, data_10488db0, data_10488dac, data_100592cc,
                            Pointer, data_10485ed4, data_10486d3c, data_100592bc,
                            Pointer, data_10485ed0, data_10486d38, data_100592ac);

extern "C" bool fn_0221edf8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
