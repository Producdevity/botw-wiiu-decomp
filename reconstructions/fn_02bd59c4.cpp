#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048fc8c, data_104905f0, data_101ba410,
                            Pointer, data_1048fbdc, data_10490534, data_101ba400,
                            Pointer, data_10485ed4, data_10486d3c, data_101ba3f0,
                            Pointer, data_10485ed0, data_10486d38, data_101ba3e0);

extern "C" bool fn_02bd59c4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
