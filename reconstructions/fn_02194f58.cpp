#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10488268, data_10488264, data_1003b150,
                            Pointer, data_10486efc, data_10486f00, data_1003b140,
                            Pointer, data_10485ed4, data_10486d3c, data_1003b120,
                            Pointer, data_10485ed0, data_10486d38, data_1003b110);

extern "C" bool fn_02194f58(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
