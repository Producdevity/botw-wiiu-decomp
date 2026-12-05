#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048fc6c, data_104905d0, data_101b8aa4,
                            Pointer, data_1048fbf8, data_10490558, data_101b8a94,
                            Pointer, data_1048fbdc, data_10490534, data_101b8a84,
                            Token, data_10485ed4, data_10486d3c, data_101b8a64,
                            Token, data_10485ed0, data_10486d38, data_101b8a54);

extern "C" bool fn_02bc9d9c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
