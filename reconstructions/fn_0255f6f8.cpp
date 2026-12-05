#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048b990, data_1048b994, data_100df7f0,
                            Pointer, data_1048a240, data_1048b98c, data_100df7e0,
                            Pointer, data_10485ed8, data_10486e88, data_100df7d0,
                            Pointer, data_10485ed0, data_10486d38, data_100df7c0);

extern "C" bool fn_0255f6f8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
