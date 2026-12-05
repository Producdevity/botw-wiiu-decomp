#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048fc30, data_10490594, data_101b65c0,
                            Pointer, data_1048fbf8, data_10490558, data_101b65b0,
                            Pointer, data_1048fbdc, data_10490534, data_101b65a0,
                            Token, data_10485ed4, data_10486d3c, data_101b6580,
                            Token, data_10485ed0, data_10486d38, data_101b6570);

extern "C" bool fn_02bb3d6c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
