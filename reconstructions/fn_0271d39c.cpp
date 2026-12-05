#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048c8cc, data_1048c8d0, data_1011cf9c,
                            Pointer, data_1048c8c4, data_1048c8c8, data_1011cf8c,
                            Pointer, data_10485ed8, data_10486e88, data_1011cf7c,
                            Pointer, data_10485ed0, data_10486d38, data_1011cf6c);

extern "C" bool fn_0271d39c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
