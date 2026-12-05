#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048fcb8, data_10490618, data_101bb828,
                            Pointer, data_1048fbdc, data_10490534, data_101bb818,
                            Pointer, data_10485ed4, data_10486d3c, data_101bb7f8,
                            Pointer, data_10485ed0, data_10486d38, data_101bb7e8);

extern "C" bool fn_02be5a48(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
