#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048b2a8, data_1048b2a4, data_100c9c98,
                            Pointer, data_1048b2a0, data_1048b29c, data_100c9c88,
                            Pointer, data_10485ed8, data_10486e88, data_100c9c78,
                            Pointer, data_10485ed0, data_10486d38, data_100c9c68);

extern "C" bool fn_024d483c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
