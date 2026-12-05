#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_104876e0, data_104876e4, data_1001d624,
                            Pointer, data_10486d68, data_10486d6c, data_1001d614,
                            Pointer, data_10485ed4, data_10486d3c, data_1001d604,
                            Pointer, data_10485ed0, data_10486d38, data_1001d5f4);

extern "C" bool fn_020eb7a0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
