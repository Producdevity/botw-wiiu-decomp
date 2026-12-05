#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10489834, data_10489838, data_10075794,
                            Pointer, data_10487d50, data_10487d54, data_10075784,
                            Pointer, data_10485ed4, data_10486d3c, data_10075774,
                            Pointer, data_10485ed0, data_10486d38, data_10075764);

extern "C" bool fn_022c5c74(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
