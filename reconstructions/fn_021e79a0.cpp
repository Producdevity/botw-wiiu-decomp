#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10488840, data_1048883c, data_1004c150,
                            Pointer, data_10488804, data_10488808, data_1004c140,
                            Pointer, data_10487e58, data_10487e5c, data_1004c130,
                            Token, data_10485ed4, data_10486d3c, data_1004c120,
                            Token, data_10485ed0, data_10486d38, data_1004c110);

extern "C" bool fn_021e79a0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
