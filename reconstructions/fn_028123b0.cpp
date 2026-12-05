#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048d308, data_1048d30c, data_1013c8f0,
                            Pointer, data_1048d2f8, data_1048d2fc, data_1013c8d0,
                            Pointer, data_10485ed8, data_10486e88, data_1013c8c0,
                            Pointer, data_10485ed0, data_10486d38, data_1013c8b0);

extern "C" bool fn_028123b0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
