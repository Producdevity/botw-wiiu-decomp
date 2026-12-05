#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048fc84, data_104905e8, data_101b9d80,
                            Pointer, data_1048fbdc, data_10490534, data_101b9d70,
                            Pointer, data_10485ed4, data_10486d3c, data_101b9d50,
                            Pointer, data_10485ed0, data_10486d38, data_101b9d40);

extern "C" bool fn_02bd3a10(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
