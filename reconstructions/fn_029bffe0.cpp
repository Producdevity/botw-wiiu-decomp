#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3_IS(Chain,
                               Pointer, data_1048eebc, data_1048eeb8, data_1017c92c,
                               Pointer, data_1048eeb4, data_1048eeb0, data_1017c93c,
                               Pointer, data_10485ecc, data_10487120, data_1017c91c);

extern "C" bool fn_029bffe0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
