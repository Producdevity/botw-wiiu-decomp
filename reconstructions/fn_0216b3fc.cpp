#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10487fb4, data_10487fb8, data_10034210,
                            Pointer, data_10487fac, data_10487fb0, data_10034200,
                            Pointer, data_10485ed4, data_10486d3c, data_100341f0,
                            Pointer, data_10485ed0, data_10486d38, data_100341e0);

extern "C" bool fn_0216b3fc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
