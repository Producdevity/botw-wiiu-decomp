#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10489234, data_10489238, data_100672cc,
                            Pointer, data_10487160, data_1048715c, data_100672bc,
                            Pointer, data_10487130, data_10487158, data_100672ac,
                            Token, data_10485ed4, data_10486d3c, data_1006729c,
                            Token, data_10485ed0, data_10486d38, data_1006728c);

extern "C" bool fn_0226a3a8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
