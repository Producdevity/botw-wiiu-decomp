#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048874c, data_10488750, data_100bb22c,
                            Pointer, data_10488744, data_10488748, data_100bb21c,
                            Pointer, data_104875b8, data_104875bc, data_100bb20c,
                            Token, data_10485ed4, data_10486d3c, data_100bb1fc,
                            Token, data_10485ed0, data_10486d38, data_100bb1ec);

extern "C" bool fn_0245dd60(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
