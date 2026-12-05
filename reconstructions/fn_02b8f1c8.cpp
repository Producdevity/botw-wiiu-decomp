#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048fbe0, data_10490538, data_101b25e8,
                            Pointer, data_1048fbdc, data_10490534, data_101b25d8,
                            Pointer, data_10485ed4, data_10486d3c, data_101b25c8,
                            Pointer, data_10485ed0, data_10486d38, data_101b25b8);

extern "C" bool fn_02b8f1c8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
