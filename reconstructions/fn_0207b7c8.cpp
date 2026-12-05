#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10486f54, data_10486f58, data_1000dcfc,
                            Pointer, data_10486f4c, data_10486f50, data_1000dcec,
                            Pointer, data_10485ed4, data_10486d3c, data_1000dcdc,
                            Pointer, data_10485ed0, data_10486d38, data_1000dccc);

extern "C" bool fn_0207b7c8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
