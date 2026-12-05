#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10487a38, data_10487a3c, data_100261cc,
                            Pointer, data_10487a28, data_10487a2c, data_100261bc,
                            Pointer, data_10487130, data_10487158, data_100261ac,
                            Token, data_10485ed4, data_10486d3c, data_1002619c,
                            Token, data_10485ed0, data_10486d38, data_1002618c);

extern "C" bool fn_02119394(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
