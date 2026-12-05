#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048bbf8, data_1048bbfc, data_100e73b0,
                            Pointer, data_1048b260, data_1048b25c, data_100e73a0,
                            Pointer, data_10485ed8, data_10486e88, data_100e7390,
                            Pointer, data_10485ed0, data_10486d38, data_100e7380);

extern "C" bool fn_0258d9d0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
