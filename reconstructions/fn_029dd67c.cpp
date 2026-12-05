#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3_IS(Chain,
                               Pointer, data_10488980, data_10488984, data_10182dc0,
                               Pointer, data_10488988, data_1048898c, data_10182d90,
                               Pointer, data_10485ecc, data_10487120, data_10182d60);

extern "C" bool fn_029dd67c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
