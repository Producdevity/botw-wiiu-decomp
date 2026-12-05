#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048b4d8, data_1048b4dc, data_100d0d78,
                            Pointer, data_1048b4d0, data_1048b4d4, data_100d0d68,
                            Pointer, data_10485ed8, data_10486e88, data_100d0d58,
                            Pointer, data_10485ed0, data_10486d38, data_100d0d48);

extern "C" bool fn_025000e4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
