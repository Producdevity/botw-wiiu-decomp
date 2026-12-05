#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10488190, data_10488194, data_1003950c,
                            Pointer, data_10488180, data_10488184, data_100394fc,
                            Pointer, data_10485ed4, data_10486d3c, data_100394d4,
                            Pointer, data_10485ed0, data_10486d38, data_100394c4);

extern "C" bool fn_02187ec0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
