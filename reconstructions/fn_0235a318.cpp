#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048a084, data_1048a088, data_1008dd24,
                            Pointer, data_10487fcc, data_10487fd0, data_1008dd14,
                            Pointer, data_10485ed4, data_10486d3c, data_1008dd04,
                            Pointer, data_10485ed0, data_10486d38, data_1008dcf4);

extern "C" bool fn_0235a318(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
