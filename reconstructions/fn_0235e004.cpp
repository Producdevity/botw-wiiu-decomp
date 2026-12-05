#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048a0bc, data_1048a0c0, data_1008e9f0,
                            Pointer, data_10487894, data_10487898, data_1008e9e0,
                            Pointer, data_10485ed4, data_10486d3c, data_1008e9d0,
                            Pointer, data_10485ed0, data_10486d38, data_1008e9c0);

extern "C" bool fn_0235e004(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
