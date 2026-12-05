#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3_IS(Chain,
                               Pointer, data_104877e8, data_104877e4, data_100980b0,
                               Pointer, data_104877e0, data_104877dc, data_10098080,
                               Pointer, data_10485ecc, data_10487120, data_10097fb0);

extern "C" bool fn_02397740(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
