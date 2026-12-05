#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10489108, data_1048910c, data_10064620,
                            Pointer, data_10487160, data_1048715c, data_10064610,
                            Pointer, data_10487130, data_10487158, data_10064600,
                            Token, data_10485ed4, data_10486d3c, data_100645f0,
                            Token, data_10485ed0, data_10486d38, data_100645e0);

extern "C" bool fn_0225d3c8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
