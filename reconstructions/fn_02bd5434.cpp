#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048fc88, data_104905ec, data_101ba13c,
                            Pointer, data_1048fbdc, data_10490534, data_101ba12c,
                            Pointer, data_10485ed4, data_10486d3c, data_101ba10c,
                            Pointer, data_10485ed0, data_10486d38, data_101ba0fc);

extern "C" bool fn_02bd5434(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
