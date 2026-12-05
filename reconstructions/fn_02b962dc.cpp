#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048fbe8, data_10490540, data_101b2ce4,
                            Pointer, data_1048fbdc, data_10490534, data_101b2cd4,
                            Pointer, data_10485ed4, data_10486d3c, data_101b2cb4,
                            Pointer, data_10485ed0, data_10486d38, data_101b2ca4);

extern "C" bool fn_02b962dc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
