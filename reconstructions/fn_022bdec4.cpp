#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3_IS(Chain,
                               Pointer, data_104877e8, data_104877e4, data_10073fac,
                               Pointer, data_104877e0, data_104877dc, data_10073f7c,
                               Pointer, data_10485ecc, data_10487120, data_10073ec4);

extern "C" bool fn_022bdec4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
