#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048fbf0, data_10490548, data_101b3674,
                            Pointer, data_1048fbdc, data_10490534, data_101b3664,
                            Pointer, data_10485ed4, data_10486d3c, data_101b3654,
                            Pointer, data_10485ed0, data_10486d38, data_101b3644);

extern "C" bool fn_02b9f8b8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
