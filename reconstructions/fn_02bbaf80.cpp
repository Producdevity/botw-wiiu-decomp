#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048fc34, data_10490598, data_101b6dc0,
                            Pointer, data_1048fbf8, data_10490558, data_101b6db0,
                            Pointer, data_1048fbdc, data_10490534, data_101b6da0,
                            Token, data_10485ed4, data_10486d3c, data_101b6d18,
                            Token, data_10485ed0, data_10486d38, data_101b6ca0);

extern "C" bool fn_02bbaf80(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
