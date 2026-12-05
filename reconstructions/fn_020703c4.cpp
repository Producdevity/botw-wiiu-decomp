#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10486e1c, data_10486e20, data_1000bb18,
                            Pointer, data_10486e14, data_10486e18, data_1000bb08,
                            Pointer, data_10485ed4, data_10486d3c, data_1000baf8,
                            Pointer, data_10485ed0, data_10486d38, data_1000bae8);

extern "C" bool fn_020703c4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
