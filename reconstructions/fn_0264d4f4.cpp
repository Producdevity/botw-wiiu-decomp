#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048c1a8, data_1048c1ac, data_100ffaa0,
                            Pointer, data_1048b1d4, data_1048b1d8, data_100ffa90,
                            Pointer, data_10485ed8, data_10486e88, data_100ffa80,
                            Pointer, data_10485ed0, data_10486d38, data_100ffa70);

extern "C" bool fn_0264d4f4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
