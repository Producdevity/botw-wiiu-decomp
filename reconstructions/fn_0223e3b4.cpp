#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10488f78, data_10488f74, data_1005f250,
                            Pointer, data_10488f70, data_10488f6c, data_1005f200,
                            Pointer, data_10485ed4, data_10486d3c, data_1005f1f0,
                            Pointer, data_10485ed0, data_10486d38, data_1005f1e0);

extern "C" bool fn_0223e3b4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
