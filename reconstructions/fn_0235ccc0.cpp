#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048a0a4, data_1048a0a8, data_1008e5c8,
                            Pointer, data_10487654, data_10487658, data_1008e588,
                            Pointer, data_10486d78, data_10486e2c, data_1008e578,
                            Token, data_10485ed4, data_10486d3c, data_1008e568,
                            Token, data_10485ed0, data_10486d38, data_1008e558);

extern "C" bool fn_0235ccc0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
