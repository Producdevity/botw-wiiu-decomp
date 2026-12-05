#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10486d88, data_10486d8c, data_1000b1a8,
                            Pointer, data_10486d80, data_10486d84, data_1000b198,
                            Pointer, data_10485ed4, data_10486d3c, data_1000b188,
                            Pointer, data_10485ed0, data_10486d38, data_1000b178);

extern "C" bool fn_0206bb80(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
