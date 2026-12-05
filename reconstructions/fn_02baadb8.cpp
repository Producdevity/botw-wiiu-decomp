#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048fc20, data_10490584, data_101b59e0,
                            Pointer, data_1048fbf8, data_10490558, data_101b59d0,
                            Pointer, data_1048fbdc, data_10490534, data_101b59c0,
                            Token, data_10485ed4, data_10486d3c, data_101b59b0,
                            Token, data_10485ed0, data_10486d38, data_101b59a0);

extern "C" bool fn_02baadb8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
