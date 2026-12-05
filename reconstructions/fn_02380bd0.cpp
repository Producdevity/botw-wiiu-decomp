#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048a2a4, data_1048a2a0, data_10094084,
                            Pointer, data_1048a274, data_1048a270, data_10094074,
                            Pointer, data_10485ed4, data_10486d3c, data_10094064,
                            Pointer, data_10485ed0, data_10486d38, data_10094054);

extern "C" bool fn_02380bd0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
