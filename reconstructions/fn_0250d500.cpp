#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3_IS(Chain,
                               Pointer, data_1048b5b0, data_1048b5b4, data_100d35d8,
                               Pointer, data_10487c50, data_10487c54, data_100d35a8,
                               Pointer, data_10485ecc, data_10487120, data_100d3538);

extern "C" bool fn_0250d500(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
