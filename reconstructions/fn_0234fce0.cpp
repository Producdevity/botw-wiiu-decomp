#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048a024, data_1048a028, data_1008c7c8,
                            Pointer, data_1048a01c, data_1048a020, data_1008c7b8,
                            Pointer, data_10485ed4, data_10486d3c, data_1008c7a8,
                            Pointer, data_10485ed0, data_10486d38, data_1008c798);

extern "C" bool fn_0234fce0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
