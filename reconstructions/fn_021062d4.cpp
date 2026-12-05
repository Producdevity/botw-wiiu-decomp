#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048787c, data_10487880, data_100219c0,
                            Pointer, data_10487874, data_10487878, data_10021930,
                            Pointer, data_10485ed4, data_10486d3c, data_10021920,
                            Pointer, data_10485ed0, data_10486d38, data_10021910);

extern "C" bool fn_021062d4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
