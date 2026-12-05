#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10486f44, data_10486f48, data_1000db84,
                            Pointer, data_10486f38, data_10486f3c, data_1000db74,
                            Pointer, data_10485ed4, data_10486d3c, data_1000db64,
                            Pointer, data_10485ed0, data_10486d38, data_1000db54);

extern "C" bool fn_0207aec4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
