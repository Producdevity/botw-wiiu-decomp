#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048a034, data_1048a038, data_1008cd9c,
                            Pointer, data_1048a01c, data_1048a020, data_1008cd8c,
                            Pointer, data_10485ed4, data_10486d3c, data_1008cd7c,
                            Pointer, data_10485ed0, data_10486d38, data_1008cd6c);

extern "C" bool fn_02353e10(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
