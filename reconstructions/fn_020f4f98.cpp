#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_104877b0, data_104877ac, data_1001f1f4,
                            Pointer, data_104877a0, data_1048779c, data_1001f1e4,
                            Pointer, data_10485ed4, data_10486d3c, data_1001f1d4,
                            Pointer, data_10485ed0, data_10486d38, data_1001f1c4);

extern "C" bool fn_020f4f98(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
