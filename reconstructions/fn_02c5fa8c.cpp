#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048fdb4, data_10490eb4, data_101c8168,
                            Pointer, data_10488a34, data_10488a38, data_101c8158,
                            Pointer, data_10485ed4, data_10486d3c, data_101c8148,
                            Pointer, data_10485ed0, data_10486d38, data_101c8138);

extern "C" bool fn_02c5fa8c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
