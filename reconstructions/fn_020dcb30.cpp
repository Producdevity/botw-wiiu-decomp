#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048761c, data_10487620, data_1001b674,
                            Pointer, data_10487614, data_10487618, data_1001b664,
                            Pointer, data_10486d78, data_10486e2c, data_1001b654,
                            Token, data_10485ed4, data_10486d3c, data_1001b644,
                            Token, data_10485ed0, data_10486d38, data_1001b634);

extern "C" bool fn_020dcb30(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
