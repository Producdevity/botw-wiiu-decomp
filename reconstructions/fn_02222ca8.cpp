#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10488df0, data_10488dec, data_10059db8,
                            Pointer, data_10487c80, data_10487c84, data_10059da8,
                            Pointer, data_10485ed4, data_10486d3c, data_10059d98,
                            Pointer, data_10485ed0, data_10486d38, data_10059d88);

extern "C" bool fn_02222ca8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
