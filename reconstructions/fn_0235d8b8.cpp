#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048a0b4, data_1048a0b8, data_1008e7ec,
                            Pointer, data_1048a0ac, data_1048a0b0, data_1008e7dc,
                            Pointer, data_10487c38, data_10487c3c, data_1008e7cc,
                            Token, data_10485ed4, data_10486d3c, data_1008e7bc,
                            Token, data_10485ed0, data_10486d38, data_1008e7ac);

extern "C" bool fn_0235d8b8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
