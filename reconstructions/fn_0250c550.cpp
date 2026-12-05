#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048b588, data_1048b58c, data_100d3078,
                            Pointer, data_1048b260, data_1048b25c, data_100d3068,
                            Pointer, data_10485ed8, data_10486e88, data_100d3058,
                            Pointer, data_10485ed0, data_10486d38, data_100d3048);

extern "C" bool fn_0250c550(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
