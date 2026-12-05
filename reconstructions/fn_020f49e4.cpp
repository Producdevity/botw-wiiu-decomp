#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_104877a8, data_104877a4, data_1001f050,
                            Pointer, data_104877a0, data_1048779c, data_1001f040,
                            Pointer, data_10485ed4, data_10486d3c, data_1001f030,
                            Pointer, data_10485ed0, data_10486d38, data_1001f020);

extern "C" bool fn_020f49e4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
