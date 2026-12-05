#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048b5f8, data_1048b5fc, data_100d3c48,
                            Pointer, data_1048b490, data_1048b494, data_100d3c08,
                            Pointer, data_10485ed8, data_10486e88, data_100d3bf8,
                            Pointer, data_10485ed0, data_10486d38, data_100d3be8);

extern "C" bool fn_0250f04c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
