#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048935c, data_10489360, data_10069ee0,
                            Pointer, data_1048926c, data_10489270, data_10069ed0,
                            Pointer, data_10485ed4, data_10486d3c, data_10069ec0,
                            Pointer, data_10485ed0, data_10486d38, data_10069eb0);

extern "C" bool fn_0227830c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
