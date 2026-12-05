#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048fcac, data_1049060c, data_101baae4,
                            Pointer, data_1048fc90, data_104905f4, data_101baaac,
                            Pointer, data_1048fbdc, data_10490534, data_101baa9c,
                            Token, data_10485ed4, data_10486d3c, data_101baa8c,
                            Token, data_10485ed0, data_10486d38, data_101baa7c);

extern "C" bool fn_02bd9774(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
