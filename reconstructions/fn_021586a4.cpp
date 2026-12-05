#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10487e40, data_10487e44, data_100304b4,
                            Pointer, data_10487e38, data_10487e3c, data_100304a4,
                            Pointer, data_10485ed4, data_10486d3c, data_10030494,
                            Pointer, data_10485ed0, data_10486d38, data_10030484);

extern "C" bool fn_021586a4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
