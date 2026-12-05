#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048b598, data_1048b59c, data_100d3210,
                            Pointer, data_1048b590, data_1048b594, data_100d3200,
                            Pointer, data_10485ed8, data_10486e88, data_100d31f0,
                            Pointer, data_10485ed0, data_10486d38, data_100d31e0);

extern "C" bool fn_0250ca00(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
