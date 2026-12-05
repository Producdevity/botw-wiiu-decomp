#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_104901ac, data_10492674, data_10287cc4,
                            Pointer, data_1048b1e4, data_1048b1e8, data_10287cb4,
                            Pointer, data_10485ed8, data_10486e88, data_10287ca4,
                            Pointer, data_10485ed0, data_10486d38, data_10287c94);

extern "C" bool fn_03159a68(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
