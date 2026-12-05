#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048fe1c, data_10494060, data_102d23e4,
                            Pointer, data_1048fe18, data_1049405c, data_102d23d4,
                            Pointer, data_10485ed4, data_10486d3c, data_102d23c4,
                            Pointer, data_10485ed0, data_10486d38, data_102d23b4);

extern "C" bool fn_03504a0c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
