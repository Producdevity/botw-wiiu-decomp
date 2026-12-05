#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_104879b4, data_104879b0, data_10024e18,
                            Pointer, data_104879ac, data_104879a8, data_10024e08,
                            Pointer, data_10485ed4, data_10486d3c, data_10024df8,
                            Pointer, data_10485ed0, data_10486d38, data_10024de8);

extern "C" bool fn_02114128(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
