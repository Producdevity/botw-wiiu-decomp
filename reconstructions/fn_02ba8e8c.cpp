#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048fbf8, data_10490558, data_101b5280,
                            Pointer, data_1048fbdc, data_10490534, data_101b5270,
                            Pointer, data_10485ed4, data_10486d3c, data_101b5260,
                            Pointer, data_10485ed0, data_10486d38, data_101b5250);

extern "C" bool fn_02ba8e8c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
