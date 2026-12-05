#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048be84, data_1048be88, data_100f35fc,
                            Pointer, data_1048b304, data_1048b308, data_100f35ec,
                            Pointer, data_10485ed8, data_10486e88, data_100f35dc,
                            Pointer, data_10485ed0, data_10486d38, data_100f35cc);

extern "C" bool fn_025fad5c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
