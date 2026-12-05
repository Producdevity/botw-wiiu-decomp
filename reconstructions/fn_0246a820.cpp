#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048b030, data_1048b034, data_100bd8e4,
                            Pointer, data_1048b02c, data_1048b028, data_100bd8d4,
                            Pointer, data_10485ed4, data_10486d3c, data_100bd8c4,
                            Pointer, data_10485ed0, data_10486d38, data_100bd8b4);

extern "C" bool fn_0246a820(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
