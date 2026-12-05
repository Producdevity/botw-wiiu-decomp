#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3_IS(Chain,
                               Pointer, data_10487b54, data_10488774, data_10062d50,
                               Pointer, data_10487b50, data_10488778, data_10062d20,
                               Pointer, data_10485ecc, data_10487120, data_10062cb0);

extern "C" bool fn_022562dc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
