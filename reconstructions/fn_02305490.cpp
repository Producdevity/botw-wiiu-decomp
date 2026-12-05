#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10489bb8, data_10489bbc, data_1007f3e0,
                            Pointer, data_10489128, data_1048912c, data_1007f3d0,
                            Pointer, data_10487130, data_10487158, data_1007f3c0,
                            Token, data_10485ed4, data_10486d3c, data_1007f3b0,
                            Token, data_10485ed0, data_10486d38, data_1007f3a0);

extern "C" bool fn_02305490(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
