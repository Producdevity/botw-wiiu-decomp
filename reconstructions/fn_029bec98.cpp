#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3_IS(Chain,
                               Pointer, data_1048eebc, data_1048eeb8, data_1017c758,
                               Pointer, data_1048eeb4, data_1048eeb0, data_1017c768,
                               Pointer, data_10485ecc, data_10487120, data_1017c6f8);

extern "C" bool fn_029bec98(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
