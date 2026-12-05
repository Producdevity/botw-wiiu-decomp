#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10489850, data_10489854, data_10075b78,
                            Pointer, data_10489844, data_10489840, data_10075b68,
                            Pointer, data_10485ed4, data_10486d3c, data_10075b58,
                            Pointer, data_10485ed0, data_10486d38, data_10075b48);

extern "C" bool fn_022c7ce8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
