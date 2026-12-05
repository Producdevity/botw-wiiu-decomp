#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048a850, data_1048a854, data_100a6f40,
                            Pointer, data_1048a84c, data_1048a848, data_100a6f30,
                            Pointer, data_10485ed4, data_10486d3c, data_100a6f20,
                            Pointer, data_10485ed0, data_10486d38, data_100a6f10);

extern "C" bool fn_023ea660(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
