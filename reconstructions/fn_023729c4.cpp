#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048a214, data_1048a210, data_10092414,
                            Pointer, data_10487130, data_10487158, data_10092404,
                            Pointer, data_10485ed4, data_10486d3c, data_100923f4,
                            Pointer, data_10485ed0, data_10486d38, data_100923e4);

extern "C" bool fn_023729c4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
