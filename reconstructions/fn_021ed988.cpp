#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_104888ec, data_104888f0, data_1004da3c,
                            Pointer, data_104888e4, data_104888e8, data_1004da2c,
                            Pointer, data_10485ed4, data_10486d3c, data_1004da1c,
                            Pointer, data_10485ed0, data_10486d38, data_1004da0c);

extern "C" bool fn_021ed988(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
