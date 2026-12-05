#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_104878a8, data_104878a4, data_1002362c,
                            Pointer, data_104877a8, data_104877a4, data_1002361c,
                            Pointer, data_104877a0, data_1048779c, data_1002360c,
                            Token, data_10485ed4, data_10486d3c, data_100235fc,
                            Token, data_10485ed0, data_10486d38, data_100235ec);

extern "C" bool fn_0210dc38(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
