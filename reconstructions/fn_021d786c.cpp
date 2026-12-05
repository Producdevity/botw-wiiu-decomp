#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_104886ac, data_104886b0, data_10047c5c,
                            Pointer, data_10488688, data_10488684, data_10047c4c,
                            Pointer, data_10488680, data_1048867c, data_10047c3c,
                            Token, data_10485ed4, data_10486d3c, data_10047c2c,
                            Token, data_10485ed0, data_10486d38, data_10047c1c);

extern "C" bool fn_021d786c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
