#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_104901b4, data_1049267c, data_10287f74,
                            Pointer, data_1048b1e4, data_1048b1e8, data_10287f64,
                            Pointer, data_10485ed8, data_10486e88, data_10287f54,
                            Pointer, data_10485ed0, data_10486d38, data_10287f44);

extern "C" bool fn_03159f38(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
