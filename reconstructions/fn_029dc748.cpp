#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3_IS(Chain,
                               Pointer, data_10488980, data_10488984, data_101829c0,
                               Pointer, data_10488988, data_1048898c, data_101829d0,
                               Pointer, data_10485ecc, data_10487120, data_101829a0);

extern "C" bool fn_029dc748(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
