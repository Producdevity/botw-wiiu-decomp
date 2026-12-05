#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048c1f0, data_1048c1f4, data_101009e0,
                            Pointer, data_1048bbf0, data_1048bbf4, data_101009d0,
                            Pointer, data_10485ed8, data_10486e88, data_101009c0,
                            Pointer, data_10485ed0, data_10486d38, data_101009b0);

extern "C" bool fn_02652e70(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
