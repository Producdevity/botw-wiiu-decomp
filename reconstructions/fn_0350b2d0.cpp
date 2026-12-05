#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10490118, data_10494098, data_102d34b4,
                            Pointer, data_10486d78, data_10486e2c, data_102d34a4,
                            Pointer, data_10485ed4, data_10486d3c, data_102d3494,
                            Pointer, data_10485ed0, data_10486d38, data_102d3484);

extern "C" bool fn_0350b2d0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
