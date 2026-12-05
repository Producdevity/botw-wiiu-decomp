#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048fca4, data_104905f8, data_101ba5d0,
                            Pointer, data_1048fc90, data_104905f4, data_101ba5c0,
                            Pointer, data_1048fbdc, data_10490534, data_101ba5b0,
                            Token, data_10485ed4, data_10486d3c, data_101ba5a0,
                            Token, data_10485ed0, data_10486d38, data_101ba590);

extern "C" bool fn_02bd609c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
