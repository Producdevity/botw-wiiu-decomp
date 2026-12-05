#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048fca8, data_104905fc, data_101ba830,
                            Pointer, data_1048fbdc, data_10490534, data_101ba820,
                            Pointer, data_10485ed4, data_10486d3c, data_101ba800,
                            Pointer, data_10485ed0, data_10486d38, data_101ba7f0);

extern "C" bool fn_02bd857c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
