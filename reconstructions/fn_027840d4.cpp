#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3_IS(Chain,
                               Pointer, data_104877e8, data_104877e4, data_1012b96c,
                               Pointer, data_104877e0, data_104877dc, data_1012b97c,
                               Pointer, data_10485ecc, data_10487120, data_1012b93c);

extern "C" bool fn_027840d4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
