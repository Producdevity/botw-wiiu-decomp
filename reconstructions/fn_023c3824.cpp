#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048a6f4, data_1048a6f8, data_100a1290,
                            Pointer, data_104898e0, data_104898dc, data_100a1280,
                            Pointer, data_104898d4, data_104898d8, data_100a1270,
                            Token, data_10485ed4, data_10486d3c, data_100a1260,
                            Token, data_10485ed0, data_10486d38, data_100a1250);

extern "C" bool fn_023c3824(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
