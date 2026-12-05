#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3_NONZERO(Chain,
                                    Pointer, data_10487c48, data_10487c4c, data_1014929c,
                                    Pointer, data_10487c50, data_10487c54, data_101492bc,
                                    Pointer, data_10485ecc, data_10487120, data_101491b4);

extern "C" bool fn_02868398(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
