#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10487654, data_10487658, data_1001c070,
                            Pointer, data_10486d78, data_10486e2c, data_1001c050,
                            Pointer, data_10485ed4, data_10486d3c, data_1001c040,
                            Pointer, data_10485ed0, data_10486d38, data_1001c030);

extern "C" bool fn_020deec0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
