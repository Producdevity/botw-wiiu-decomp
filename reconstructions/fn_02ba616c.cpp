#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048fbfc, data_1049055c, data_101b40a0,
                            Pointer, data_1048fbf8, data_10490558, data_101b4090,
                            Pointer, data_1048fbdc, data_10490534, data_101b4080,
                            Token, data_10485ed4, data_10486d3c, data_101b3ff8,
                            Token, data_10485ed0, data_10486d38, data_101b3fe8);

extern "C" bool fn_02ba616c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
