#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048a368, data_1048a36c, data_1009672c,
                            Pointer, data_10486d68, data_10486d6c, data_1009671c,
                            Pointer, data_10485ed4, data_10486d3c, data_1009670c,
                            Pointer, data_10485ed0, data_10486d38, data_100966fc);

extern "C" bool fn_0238dad8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
