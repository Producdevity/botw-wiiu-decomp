#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10488f80, data_10488f84, data_1005f460,
                            Pointer, data_1048888c, data_10488890, data_1005f450,
                            Pointer, data_10485ed4, data_10486d3c, data_1005f440,
                            Pointer, data_10485ed0, data_10486d38, data_1005f430);

extern "C" bool fn_0223e8b0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
