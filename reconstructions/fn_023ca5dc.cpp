#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048a724, data_1048a728, data_100a221c,
                            Pointer, data_104898f8, data_104898f4, data_100a220c,
                            Pointer, data_10485ed4, data_10486d3c, data_100a21fc,
                            Pointer, data_10485ed0, data_10486d38, data_100a21ec);

extern "C" bool fn_023ca5dc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
