#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_104873cc, data_104873d0, data_100179dc,
                            Pointer, data_104873c4, data_104873c8, data_100179cc,
                            Pointer, data_10485ed4, data_10486d3c, data_100179bc,
                            Pointer, data_10485ed0, data_10486d38, data_100179ac);

extern "C" bool fn_020c5cf0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
