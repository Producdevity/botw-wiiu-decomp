#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048d0f8, data_1048d0fc, data_1013a2e8,
                            Pointer, data_104892c8, data_1048b1fc, data_1013a298,
                            Pointer, data_10485ed8, data_10486e88, data_1013a288,
                            Pointer, data_10485ed0, data_10486d38, data_1013a278);

extern "C" bool fn_02800b34(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
