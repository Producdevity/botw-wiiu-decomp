#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048a798, data_1048a79c, data_100a3e5c,
                            Pointer, data_1048a794, data_1048a790, data_100a3e4c,
                            Pointer, data_10485ed4, data_10486d3c, data_100a3e3c,
                            Pointer, data_10485ed0, data_10486d38, data_100a3e2c);

extern "C" bool fn_023d89ac(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
