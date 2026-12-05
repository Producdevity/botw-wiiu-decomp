#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10488ac4, data_10488ac8, data_10052980,
                            Pointer, data_104887e8, data_104887e4, data_10052970,
                            Pointer, data_10485ed4, data_10486d3c, data_10052960,
                            Pointer, data_10485ed0, data_10486d38, data_10052950);

extern "C" bool fn_02205e98(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
