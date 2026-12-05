#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3_NONZERO(Chain,
                                    Pointer, data_10487c48, data_10487c4c, data_101539a8,
                                    Pointer, data_10487c50, data_10487c54, data_101539b8,
                                    Pointer, data_10485ecc, data_10487120, data_10153938);

extern "C" bool fn_028a48ec(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
