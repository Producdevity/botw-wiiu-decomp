#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048fcd4, data_10490620, data_101bc144,
                            Pointer, data_1048fbdc, data_10490534, data_101bc134,
                            Pointer, data_10485ed4, data_10486d3c, data_101bc124,
                            Pointer, data_10485ed0, data_10486d38, data_101bc114);

extern "C" bool fn_02bef69c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
