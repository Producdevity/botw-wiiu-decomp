#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048a77c, data_1048a780, data_100a3480,
                            Pointer, data_1048a774, data_1048a778, data_100a3460,
                            Pointer, data_10485ed4, data_10486d3c, data_100a3450,
                            Pointer, data_10485ed0, data_10486d38, data_100a3440);

extern "C" bool fn_023d2dbc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
