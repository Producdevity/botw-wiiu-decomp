#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_104876c8, data_104876c4, data_1001d218,
                            Pointer, data_104876a4, data_104876a0, data_1001d1f8,
                            Pointer, data_10485ed4, data_10486d3c, data_1001d1e8,
                            Pointer, data_10485ed0, data_10486d38, data_1001d1d8);

extern "C" bool fn_020ea378(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
