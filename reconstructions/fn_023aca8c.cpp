#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048a5bc, data_1048a5c0, data_1009d0f8,
                            Pointer, data_10486d78, data_10486e2c, data_1009d0e8,
                            Pointer, data_10485ed4, data_10486d3c, data_1009d0d8,
                            Pointer, data_10485ed0, data_10486d38, data_1009d0c8);

extern "C" bool fn_023aca8c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
