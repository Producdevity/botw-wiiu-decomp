#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10487b18, data_10487b1c, data_1029ebbc,
                            Pointer, data_10487614, data_10487618, data_1029ebac,
                            Pointer, data_10486d78, data_10486e2c, data_1029eb9c,
                            Token, data_10485ed4, data_10486d3c, data_1029eb8c,
                            Token, data_10485ed0, data_10486d38, data_1029eb7c);

extern "C" bool fn_0327fb44(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
