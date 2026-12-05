#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_104883b4, data_104883b8, data_1003e824,
                            Pointer, data_104883ac, data_104883b0, data_1003e814,
                            Pointer, data_10485ed4, data_10486d3c, data_1003e804,
                            Pointer, data_10485ed0, data_10486d38, data_1003e7f4);

extern "C" bool fn_021a7558(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
