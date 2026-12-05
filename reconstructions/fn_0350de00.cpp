#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10486d7c, data_104940d8, data_102d3b78,
                            Pointer, data_10486d78, data_10486e2c, data_102d3b68,
                            Pointer, data_10485ed4, data_10486d3c, data_102d3b58,
                            Pointer, data_10485ed0, data_10486d38, data_102d3b48);

extern "C" bool fn_0350de00(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
