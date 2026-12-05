#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3_IS(Chain,
                               Pointer, data_10488980, data_10488984, data_1018280c,
                               Pointer, data_10488988, data_1048898c, data_1018281c,
                               Pointer, data_10485ecc, data_10487120, data_101827fc);

extern "C" bool fn_029dbb80(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
