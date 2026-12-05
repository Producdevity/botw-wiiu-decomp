#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3_IS(Chain,
                               Pointer, data_10487b54, data_10488774, data_1005d1cc,
                               Pointer, data_10487b50, data_10488778, data_1005d19c,
                               Pointer, data_10485ecc, data_10487120, data_1005d0ec);

extern "C" bool fn_02232910(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
