#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3_IS(Chain,
                               Pointer, data_10488980, data_10488984, data_100fd070,
                               Pointer, data_10488988, data_1048898c, data_100fd080,
                               Pointer, data_10485ecc, data_10487120, data_100fd040);

extern "C" bool fn_0263abfc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
