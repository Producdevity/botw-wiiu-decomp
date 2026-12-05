#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10489320, data_10489324, data_10069358,
                            Pointer, data_10488f70, data_10488f6c, data_10069348,
                            Pointer, data_10485ed4, data_10486d3c, data_10069338,
                            Pointer, data_10485ed0, data_10486d38, data_10069328);

extern "C" bool fn_0227366c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
