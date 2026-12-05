#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10486ea4, data_10486ea8, data_1000cb04,
                            Pointer, data_10486e9c, data_10486ea0, data_1000caf4,
                            Pointer, data_10485ed4, data_10486d3c, data_1000cae4,
                            Pointer, data_10485ed0, data_10486d38, data_1000cad4);

extern "C" bool fn_0207601c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
