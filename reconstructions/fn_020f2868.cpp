#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048773c, data_10487740, data_1001e6d4,
                            Pointer, data_10486d80, data_10486d84, data_1001e6c4,
                            Pointer, data_10485ed4, data_10486d3c, data_1001e6b4,
                            Pointer, data_10485ed0, data_10486d38, data_1001e6a4);

extern "C" bool fn_020f2868(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
