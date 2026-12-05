#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_104880a0, data_104880a4, data_100367e0,
                            Pointer, data_10487eb8, data_10487ebc, data_100367d0,
                            Pointer, data_10485ed4, data_10486d3c, data_100367c0,
                            Pointer, data_10485ed0, data_10486d38, data_100367b0);

extern "C" bool fn_0217a128(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
