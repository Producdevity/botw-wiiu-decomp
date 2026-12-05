#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048c054, data_1048c058, data_100fa378,
                            Pointer, data_1048b1e4, data_1048b1e8, data_100fa368,
                            Pointer, data_10485ed8, data_10486e88, data_100fa358,
                            Pointer, data_10485ed0, data_10486d38, data_100fa348);

extern "C" bool fn_0262846c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
