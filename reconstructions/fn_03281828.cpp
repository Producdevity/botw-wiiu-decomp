#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048fe3c, data_10492984, data_1029f5e8,
                            Pointer, data_10486d78, data_10486e2c, data_1029f5d8,
                            Pointer, data_10485ed4, data_10486d3c, data_1029f5c8,
                            Pointer, data_10485ed0, data_10486d38, data_1029f5b8);

extern "C" bool fn_03281828(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
