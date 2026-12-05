#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048d6e8, data_1048d6ec, data_101470a0,
                            Pointer, data_1048d6d0, data_1048d6d4, data_10147090,
                            Pointer, data_10485ed8, data_10486e88, data_10147080,
                            Pointer, data_10485ed0, data_10486d38, data_10147070);

extern "C" bool fn_0285761c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
