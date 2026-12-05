#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048a09c, data_1048a0a0, data_1008e3d4,
                            Pointer, data_1048a094, data_1048a098, data_1008e3c4,
                            Pointer, data_10487fcc, data_10487fd0, data_1008e3b4,
                            Token, data_10485ed4, data_10486d3c, data_1008e3a4,
                            Token, data_10485ed0, data_10486d38, data_1008e394);

extern "C" bool fn_0235c588(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
