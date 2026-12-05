#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3_NONZERO(Chain,
                                    Pointer, data_10487c48, data_10487c4c, data_1011b350,
                                    Pointer, data_10487c50, data_10487c54, data_1011b3a0,
                                    Pointer, data_10485ecc, data_10487120, data_1011b2c0);

extern "C" bool fn_02713e68(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
