#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048d410, data_1048d414, data_1013fe58,
                            Pointer, data_1048d3f8, data_1048d3fc, data_1013fe28,
                            Pointer, data_10485ed8, data_10486e88, data_1013fe18,
                            Pointer, data_10485ed0, data_10486d38, data_1013fe08);

extern "C" bool fn_0282b85c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
