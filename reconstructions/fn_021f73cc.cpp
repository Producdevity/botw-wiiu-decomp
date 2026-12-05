#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_104889a0, data_104889a4, data_1004f4b0,
                            Pointer, data_10488990, data_10488994, data_1004f4a0,
                            Pointer, data_10485ed4, data_10486d3c, data_1004f490,
                            Pointer, data_10485ed0, data_10486d38, data_1004f480);

extern "C" bool fn_021f73cc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
