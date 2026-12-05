#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10487930, data_1048792c, data_10070020,
                            Pointer, data_10487928, data_10487924, data_10070010,
                            Pointer, data_10487920, data_1048791c, data_10070000,
                            Token, data_10485ed4, data_10486d3c, data_1006fff0,
                            Token, data_10485ed0, data_10486d38, data_1006ffe0);

extern "C" bool fn_0229ffbc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
