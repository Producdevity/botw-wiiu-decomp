#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048a08c, data_1048a090, data_1008dea0,
                            Pointer, data_10487fcc, data_10487fd0, data_1008de90,
                            Pointer, data_10485ed4, data_10486d3c, data_1008de80,
                            Pointer, data_10485ed0, data_10486d38, data_1008de70);

extern "C" bool fn_0235ae00(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
