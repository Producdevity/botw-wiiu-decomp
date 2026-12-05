#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3_NONZERO(Chain,
                                    Pointer, data_10487c48, data_10487c4c, data_1011f684,
                                    Pointer, data_10487c50, data_10487c54, data_1011f6a4,
                                    Pointer, data_10485ecc, data_10487120, data_1011f614);

extern "C" bool fn_0272f508(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
