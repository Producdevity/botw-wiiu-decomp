#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048fc7c, data_104905e0, data_101b98fc,
                            Pointer, data_1048fbf8, data_10490558, data_101b98ec,
                            Pointer, data_1048fbdc, data_10490534, data_101b98dc,
                            Token, data_10485ed4, data_10486d3c, data_101b98cc,
                            Token, data_10485ed0, data_10486d38, data_101b98bc);

extern "C" bool fn_02bce3b0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
