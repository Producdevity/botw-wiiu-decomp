#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048c03c, data_1048c040, data_100f9b88,
                            Pointer, data_1048b688, data_1048b684, data_100f9b78,
                            Pointer, data_10485ed8, data_10486e88, data_100f9b68,
                            Pointer, data_10485ed0, data_10486d38, data_100f9b58);

extern "C" bool fn_02624d4c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
