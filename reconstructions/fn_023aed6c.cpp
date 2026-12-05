#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048a5d4, data_1048a5d8, data_1009d67c,
                            Pointer, data_1048a5d0, data_1048a5cc, data_1009d66c,
                            Pointer, data_10485ed4, data_10486d3c, data_1009d65c,
                            Pointer, data_10485ed0, data_10486d38, data_1009d64c);

extern "C" bool fn_023aed6c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
