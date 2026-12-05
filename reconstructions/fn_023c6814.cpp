#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048a70c, data_1048a710, data_100a172c,
                            Pointer, data_1048a704, data_1048a708, data_100a170c,
                            Pointer, data_10485ed4, data_10486d3c, data_100a1694,
                            Pointer, data_10485ed0, data_10486d38, data_100a1684);

extern "C" bool fn_023c6814(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
