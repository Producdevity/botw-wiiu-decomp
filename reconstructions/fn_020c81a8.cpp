#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_104874c8, data_104874cc, data_10018130,
                            Pointer, data_104873cc, data_104873d0, data_10018120,
                            Pointer, data_104873c4, data_104873c8, data_10018110,
                            Token, data_10485ed4, data_10486d3c, data_10018100,
                            Token, data_10485ed0, data_10486d38, data_100180f0);

extern "C" bool fn_020c81a8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
