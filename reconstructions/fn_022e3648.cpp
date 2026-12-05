#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3_IS(Chain,
                               Pointer, data_104877e8, data_104877e4, data_100792e8,
                               Pointer, data_104877e0, data_104877dc, data_100792b8,
                               Pointer, data_10485ecc, data_10487120, data_10079268);

extern "C" bool fn_022e3648(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
