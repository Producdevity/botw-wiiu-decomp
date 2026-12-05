#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048b1dc, data_1048b1e0, data_100c820c,
                            Pointer, data_1048b1d4, data_1048b1d8, data_100c81fc,
                            Pointer, data_10485ed8, data_10486e88, data_100c81ec,
                            Pointer, data_10485ed0, data_10486d38, data_100c81dc);

extern "C" bool fn_024c5c6c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
