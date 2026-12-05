#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3_IS(Chain,
                               Pointer, data_10487b54, data_10488774, data_1004a280,
                               Pointer, data_10487b50, data_10488778, data_1004a250,
                               Pointer, data_10485ecc, data_10487120, data_1004a1b0);

extern "C" bool fn_021e024c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
