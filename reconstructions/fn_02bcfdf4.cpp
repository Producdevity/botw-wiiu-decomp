#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048fc80, data_104905e4, data_101b9b10,
                            Pointer, data_1048fbdc, data_10490534, data_101b9b00,
                            Pointer, data_10485ed4, data_10486d3c, data_101b9af0,
                            Pointer, data_10485ed0, data_10486d38, data_101b9ae0);

extern "C" bool fn_02bcfdf4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
