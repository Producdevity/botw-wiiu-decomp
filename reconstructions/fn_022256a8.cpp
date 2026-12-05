#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_104881a0, data_104881a4, data_1005a9d0,
                            Pointer, data_10488198, data_1048819c, data_1005a9c0,
                            Pointer, data_10487c80, data_10487c84, data_1005a9b0,
                            Token, data_10485ed4, data_10486d3c, data_1005a9a0,
                            Token, data_10485ed0, data_10486d38, data_1005a990);

extern "C" bool fn_022256a8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
