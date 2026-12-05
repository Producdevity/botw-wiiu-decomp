#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10487364, data_10487368, data_1008d7e8,
                            Pointer, data_1048735c, data_10487360, data_1008d7d8,
                            Pointer, data_10485ed4, data_10486d3c, data_1008d7c8,
                            Pointer, data_10485ed0, data_10486d38, data_1008d7b8);

extern "C" bool fn_0235747c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
