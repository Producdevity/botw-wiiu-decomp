#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048709c, data_104870a0, data_1000ffe0,
                            Pointer, data_1048708c, data_10487090, data_1000ffd0,
                            Pointer, data_10485ed4, data_10486d3c, data_1000ffc0,
                            Pointer, data_10485ed0, data_10486d38, data_1000ffb0);

extern "C" bool fn_02086d90(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
