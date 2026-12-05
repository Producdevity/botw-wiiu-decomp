#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10489c38, data_10489c3c, data_10080dbc,
                            Pointer, data_10489c30, data_10489c34, data_10080dac,
                            Pointer, data_10485ed4, data_10486d3c, data_10080d9c,
                            Pointer, data_10485ed0, data_10486d38, data_10080d8c);

extern "C" bool fn_0230a1b4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
