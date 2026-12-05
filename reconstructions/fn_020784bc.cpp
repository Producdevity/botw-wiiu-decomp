#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10486f04, data_10486f08, data_1000d520,
                            Pointer, data_10486efc, data_10486f00, data_1000d510,
                            Pointer, data_10485ed4, data_10486d3c, data_1000d4f0,
                            Pointer, data_10485ed0, data_10486d38, data_1000d4e0);

extern "C" bool fn_020784bc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
