#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048b1bc, data_1048b1c0, data_100c7c78,
                            Pointer, data_1048b1b4, data_1048b1b8, data_100c7c68,
                            Pointer, data_10485ed8, data_10486e88, data_100c7c58,
                            Pointer, data_10485ed0, data_10486d38, data_100c7c48);

extern "C" bool fn_024c3aec(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
