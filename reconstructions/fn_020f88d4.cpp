#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3_IS(Chain,
                               Pointer, data_104877e8, data_104877e4, data_1001f87c,
                               Pointer, data_104877e0, data_104877dc, data_1001f88c,
                               Pointer, data_10485ecc, data_10487120, data_1001f83c);

extern "C" bool fn_020f88d4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
