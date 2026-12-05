#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3_IS(Chain,
                               Pointer, data_1048b5b0, data_1048b5b4, data_101ab664,
                               Pointer, data_10487c50, data_10487c54, data_101ab634,
                               Pointer, data_10485ecc, data_10487120, data_101ab504);

extern "C" bool fn_02b14bd8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
