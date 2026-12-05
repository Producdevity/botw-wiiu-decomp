#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048fbd0, data_10492980, data_1029f250,
                            Pointer, data_10486d78, data_10486e2c, data_1029f240,
                            Pointer, data_10485ed4, data_10486d3c, data_1029f230,
                            Pointer, data_10485ed0, data_10486d38, data_1029f220);

extern "C" bool fn_03280e60(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
