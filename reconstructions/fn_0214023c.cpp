#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3_NONZERO(Chain,
                                    Pointer, data_10487c48, data_10487c4c, data_1002b5d8,
                                    Pointer, data_10487c50, data_10487c54, data_1002b618,
                                    Pointer, data_10485ecc, data_10487120, data_1002b548);

extern "C" bool fn_0214023c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
