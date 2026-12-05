#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048a2ac, data_1048a2a8, data_10094348,
                            Pointer, data_1048a274, data_1048a270, data_10094338,
                            Pointer, data_10485ed4, data_10486d3c, data_10094328,
                            Pointer, data_10485ed0, data_10486d38, data_10094318);

extern "C" bool fn_02383304(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
