#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_104887fc, data_10488800, data_1004b5e8,
                            Pointer, data_104887e8, data_104887e4, data_1004b5d8,
                            Pointer, data_10485ed4, data_10486d3c, data_1004b5c8,
                            Pointer, data_10485ed0, data_10486d38, data_1004b5b8);

extern "C" bool fn_021e5180(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
