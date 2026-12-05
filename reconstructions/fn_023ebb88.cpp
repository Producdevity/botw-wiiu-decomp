#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048a860, data_1048a864, data_100a727c,
                            Pointer, data_1048a85c, data_1048a858, data_100a726c,
                            Pointer, data_10485ed4, data_10486d3c, data_100a725c,
                            Pointer, data_10485ed0, data_10486d38, data_100a724c);

extern "C" bool fn_023ebb88(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
