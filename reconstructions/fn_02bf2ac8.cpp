#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048fc90, data_104905f4, data_101bc3f8,
                            Pointer, data_1048fbdc, data_10490534, data_101bc3e8,
                            Pointer, data_10485ed4, data_10486d3c, data_101bc3d8,
                            Pointer, data_10485ed0, data_10486d38, data_101bc3c8);

extern "C" bool fn_02bf2ac8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
