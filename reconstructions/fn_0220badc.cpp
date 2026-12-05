#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3_NONZERO(Chain,
                                    Pointer, data_10488b20, data_10488b24, data_10053970,
                                    Pointer, data_10488b28, data_10488b2c, data_10053a40,
                                    Pointer, data_10485ecc, data_10487120, data_10053870);

extern "C" bool fn_0220badc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
