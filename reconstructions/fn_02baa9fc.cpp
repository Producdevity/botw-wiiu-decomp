#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048fc1c, data_10490580, data_101b57c8,
                            Pointer, data_1048fbf8, data_10490558, data_101b57b8,
                            Pointer, data_1048fbdc, data_10490534, data_101b57a8,
                            Token, data_10485ed4, data_10486d3c, data_101b5798,
                            Token, data_10485ed0, data_10486d38, data_101b5788);

extern "C" bool fn_02baa9fc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
