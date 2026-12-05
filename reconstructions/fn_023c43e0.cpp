#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048a6fc, data_1048a700, data_100a148c,
                            Pointer, data_1048909c, data_10489098, data_100a147c,
                            Pointer, data_1048908c, data_10489088, data_100a146c,
                            Token, data_10485ed4, data_10486d3c, data_100a144c,
                            Token, data_10485ed0, data_10486d38, data_100a143c);

extern "C" bool fn_023c43e0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
