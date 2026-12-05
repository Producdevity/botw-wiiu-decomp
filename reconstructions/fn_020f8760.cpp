#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_104877d8, data_104877d4, data_1001f86c,
                            Pointer, data_10486f4c, data_10486f50, data_1001f85c,
                            Pointer, data_10485ed4, data_10486d3c, data_1001f84c,
                            Pointer, data_10485ed0, data_10486d38, data_1001f83c);

extern "C" bool fn_020f8760(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
