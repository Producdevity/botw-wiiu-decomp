#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048827c, data_10488280, data_1003b45c,
                            Pointer, data_10486efc, data_10486f00, data_1003b44c,
                            Pointer, data_10485ed4, data_10486d3c, data_1003b43c,
                            Pointer, data_10485ed0, data_10486d38, data_1003b42c);

extern "C" bool fn_02195468(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
