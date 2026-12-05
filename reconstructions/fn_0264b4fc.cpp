#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048c190, data_1048c194, data_100ff3d0,
                            Pointer, data_1048c188, data_1048c18c, data_100ff3c0,
                            Pointer, data_10485ed8, data_10486e88, data_100ff3b0,
                            Pointer, data_10485ed0, data_10486d38, data_100ff3a0);

extern "C" bool fn_0264b4fc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
