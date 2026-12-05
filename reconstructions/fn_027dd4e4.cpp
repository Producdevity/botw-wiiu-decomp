#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3_NONZERO(Chain,
                                    Pointer, data_10487c48, data_10487c4c, data_10134820,
                                    Pointer, data_10487c50, data_10487c54, data_101347d0,
                                    Pointer, data_10485ecc, data_10487120, data_101346f8);

extern "C" bool fn_027dd4e4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
