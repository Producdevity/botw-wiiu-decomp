#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048c220, data_1048c224, data_10101500,
                            Pointer, data_1048c218, data_1048c21c, data_101014f0,
                            Pointer, data_10485ed8, data_10486e88, data_101014e0,
                            Pointer, data_10485ed0, data_10486d38, data_101014d0);

extern "C" bool fn_02658164(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
