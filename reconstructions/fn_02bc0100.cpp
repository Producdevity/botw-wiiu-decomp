#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048fc40, data_104905a4, data_101b75ac,
                            Pointer, data_1048fbf8, data_10490558, data_101b759c,
                            Pointer, data_1048fbdc, data_10490534, data_101b758c,
                            Token, data_10485ed4, data_10486d3c, data_101b7514,
                            Token, data_10485ed0, data_10486d38, data_101b749c);

extern "C" bool fn_02bc0100(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
