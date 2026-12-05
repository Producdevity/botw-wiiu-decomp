#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10488b30, data_10488b34, data_100536e4,
                            Pointer, data_10487c80, data_10487c84, data_1005365c,
                            Pointer, data_10485ed4, data_10486d3c, data_1005364c,
                            Pointer, data_10485ed0, data_10486d38, data_1005363c);

extern "C" bool fn_02209834(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
