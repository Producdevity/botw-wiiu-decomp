#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048cc8c, data_1048cc90, data_10128810,
                            Pointer, data_1048b1d4, data_1048b1d8, data_10128800,
                            Pointer, data_10485ed8, data_10486e88, data_101287f0,
                            Pointer, data_10485ed0, data_10486d38, data_101287e0);

extern "C" bool fn_02768a50(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
