#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048bfbc, data_1048bfc0, data_100f7de4,
                            Pointer, data_1048bfac, data_1048bfb0, data_100f7dd4,
                            Pointer, data_10485ed8, data_10486e88, data_100f7dc4,
                            Pointer, data_10485ed0, data_10486d38, data_100f7db4);

extern "C" bool fn_0261992c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
