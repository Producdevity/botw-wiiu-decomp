#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10489094, data_10489090, data_10062b54,
                            Pointer, data_1048908c, data_10489088, data_10062b44,
                            Pointer, data_10485ed4, data_10486d3c, data_10062b34,
                            Pointer, data_10485ed0, data_10486d38, data_10062b24);

extern "C" bool fn_022549f8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
