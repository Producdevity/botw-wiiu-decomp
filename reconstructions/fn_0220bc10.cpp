#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3_NONZERO(Chain,
                                    Pointer, data_104887c4, data_104887c8, data_100539c0,
                                    Pointer, data_104887cc, data_104887d0, data_10053a40,
                                    Pointer, data_10485ecc, data_10487120, data_10053870);

extern "C" bool fn_0220bc10(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
