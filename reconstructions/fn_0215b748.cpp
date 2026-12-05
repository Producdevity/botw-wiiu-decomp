#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10487e88, data_10487e84, data_10030c9c,
                            Pointer, data_10487e80, data_10487e7c, data_10030c7c,
                            Pointer, data_10487e78, data_10487e74, data_10030c6c,
                            Token, data_10485ed4, data_10486d3c, data_10030c5c,
                            Token, data_10485ed0, data_10486d38, data_10030c4c);

extern "C" bool fn_0215b748(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
