#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10486f24, data_10486f28, data_1000da14,
                            Pointer, data_10486f1c, data_10486f20, data_1000da04,
                            Pointer, data_10485ed4, data_10486d3c, data_1000d9f4,
                            Pointer, data_10485ed0, data_10486d38, data_1000d9e4);

extern "C" bool fn_0207a8a8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
