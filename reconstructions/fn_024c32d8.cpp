#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048b19c, data_1048b1a0, data_100c7ad0,
                            Pointer, data_1048b194, data_1048b198, data_100c7ac0,
                            Pointer, data_10485ed8, data_10486e88, data_100c7ab0,
                            Pointer, data_10485ed0, data_10486d38, data_100c7aa0);

extern "C" bool fn_024c32d8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
