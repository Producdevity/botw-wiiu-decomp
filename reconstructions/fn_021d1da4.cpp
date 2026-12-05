#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048862c, data_10488630, data_100464fc,
                            Pointer, data_10487fd4, data_10487fd8, data_100464ec,
                            Pointer, data_10487fcc, data_10487fd0, data_100464dc,
                            Token, data_10485ed4, data_10486d3c, data_100464cc,
                            Token, data_10485ed0, data_10486d38, data_100464bc);

extern "C" bool fn_021d1da4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
