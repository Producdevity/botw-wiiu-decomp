#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048fcb0, data_10490610, data_101bad90,
                            Pointer, data_1048fbdc, data_10490534, data_101bad80,
                            Pointer, data_10485ed4, data_10486d3c, data_101bad60,
                            Pointer, data_10485ed0, data_10486d38, data_101bad50);

extern "C" bool fn_02be1078(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
