#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048b5e8, data_1048b5ec, data_100f7a64,
                            Pointer, data_1048b5e0, data_1048b5e4, data_100f7a44,
                            Pointer, data_10485ed8, data_10486e88, data_100f7a34,
                            Pointer, data_10485ed0, data_10486d38, data_100f7a24);

extern "C" bool fn_02618ecc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
