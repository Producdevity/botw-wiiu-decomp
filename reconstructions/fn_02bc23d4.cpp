#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048fc58, data_104905bc, data_101b7ee8,
                            Pointer, data_1048fbf8, data_10490558, data_101b7ed8,
                            Pointer, data_1048fbdc, data_10490534, data_101b7ec8,
                            Token, data_10485ed4, data_10486d3c, data_101b7eb8,
                            Token, data_10485ed0, data_10486d38, data_101b7ea8);

extern "C" bool fn_02bc23d4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
