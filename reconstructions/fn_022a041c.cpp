#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10487928, data_10487924, data_10070198,
                            Pointer, data_10487920, data_1048791c, data_10070188,
                            Pointer, data_10485ed4, data_10486d3c, data_10070178,
                            Pointer, data_10485ed0, data_10486d38, data_10070168);

extern "C" bool fn_022a041c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
