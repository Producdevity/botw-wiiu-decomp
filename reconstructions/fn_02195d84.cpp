#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048828c, data_10488290, data_1003b780,
                            Pointer, data_10487160, data_1048715c, data_1003b770,
                            Pointer, data_10487130, data_10487158, data_1003b760,
                            Token, data_10485ed4, data_10486d3c, data_1003b750,
                            Token, data_10485ed0, data_10486d38, data_1003b740);

extern "C" bool fn_02195d84(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
