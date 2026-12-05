#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10488108, data_1048810c, data_10037228,
                            Pointer, data_104873dc, data_104873e0, data_10037218,
                            Pointer, data_10485ed4, data_10486d3c, data_10037208,
                            Pointer, data_10485ed0, data_10486d38, data_100371f8);

extern "C" bool fn_0217cd10(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
