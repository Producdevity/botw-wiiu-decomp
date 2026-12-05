#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048a114, data_1048a118, data_1008f9e8,
                            Pointer, data_1048a100, data_1048a0fc, data_1008f9d8,
                            Pointer, data_10485ed4, data_10486d3c, data_1008f9c8,
                            Pointer, data_10485ed0, data_10486d38, data_1008f9b8);

extern "C" bool fn_02362b00(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
