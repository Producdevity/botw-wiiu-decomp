#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048ff04, data_10490fa4, data_101cec94,
                            Pointer, data_10488a3c, data_10488a40, data_101cec84,
                            Pointer, data_10488a34, data_10488a38, data_101cec74,
                            Token, data_10485ed4, data_10486d3c, data_101cec64,
                            Token, data_10485ed0, data_10486d38, data_101cec54);

extern "C" bool fn_02c8e6f0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
