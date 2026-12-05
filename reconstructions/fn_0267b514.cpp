#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048c390, data_1048c394, data_10107390,
                            Pointer, data_1048c33c, data_1048c340, data_10107380,
                            Pointer, data_10485ed8, data_10486e88, data_10107370,
                            Pointer, data_10485ed0, data_10486d38, data_10107360);

extern "C" bool fn_0267b514(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
