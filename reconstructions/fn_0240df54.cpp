#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048aa8c, data_1048aa90, data_100ac91c,
                            Pointer, data_1048aa84, data_1048aa88, data_100ac90c,
                            Pointer, data_10485ed4, data_10486d3c, data_100ac8fc,
                            Pointer, data_10485ed0, data_10486d38, data_100ac8ec);

extern "C" bool fn_0240df54(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
