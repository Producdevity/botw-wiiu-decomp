#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048c1b8, data_1048c1bc, data_100ffd30,
                            Pointer, data_1048c1b0, data_1048c1b4, data_100ffce0,
                            Pointer, data_10485ed8, data_10486e88, data_100ffcd0,
                            Pointer, data_10485ed0, data_10486d38, data_100ffcc0);

extern "C" bool fn_0264e1a4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
