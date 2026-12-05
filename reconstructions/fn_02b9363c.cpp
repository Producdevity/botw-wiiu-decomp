#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048fbe4, data_1049053c, data_101b29a8,
                            Pointer, data_1048fbdc, data_10490534, data_101b2998,
                            Pointer, data_10485ed4, data_10486d3c, data_101b2978,
                            Pointer, data_10485ed0, data_10486d38, data_101b2968);

extern "C" bool fn_02b9363c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
