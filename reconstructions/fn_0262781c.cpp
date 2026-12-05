#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048c048, data_1048c044, data_100f9e68,
                            Pointer, data_104892c8, data_1048b1fc, data_100f9e48,
                            Pointer, data_10485ed8, data_10486e88, data_100f9e38,
                            Pointer, data_10485ed0, data_10486d38, data_100f9d58);

extern "C" bool fn_0262781c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
