#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048df24, data_1048df28, data_10167d98,
                            Pointer, data_1048b3b8, data_1048b3bc, data_10167d88,
                            Pointer, data_10485ed8, data_10486e88, data_10167d78,
                            Pointer, data_10485ed0, data_10486d38, data_10167d68);

extern "C" bool fn_02929a3c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
