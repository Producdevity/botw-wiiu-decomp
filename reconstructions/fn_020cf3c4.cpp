#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10487548, data_1048754c, data_100193f4,
                            Pointer, data_10487540, data_10487544, data_100193e4,
                            Pointer, data_10485ed4, data_10486d3c, data_100193d4,
                            Pointer, data_10485ed0, data_10486d38, data_100193c4);

extern "C" bool fn_020cf3c4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
