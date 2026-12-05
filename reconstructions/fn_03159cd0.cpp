#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_104901b0, data_10492678, data_10287e1c,
                            Pointer, data_1048b1e4, data_1048b1e8, data_10287e0c,
                            Pointer, data_10485ed8, data_10486e88, data_10287dfc,
                            Pointer, data_10485ed0, data_10486d38, data_10287dec);

extern "C" bool fn_03159cd0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
