#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10486eec, data_10486ef0, data_1000d20c,
                            Pointer, data_10486ee4, data_10486ee8, data_1000d1fc,
                            Pointer, data_10485ed4, data_10486d3c, data_1000d1ec,
                            Pointer, data_10485ed0, data_10486d38, data_1000d1dc);

extern "C" bool fn_0207724c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
