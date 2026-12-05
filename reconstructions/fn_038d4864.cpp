#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_104964bc, data_10496808, data_10332b98,
                            Pointer, data_10485f08, data_1048b0d8, data_10332b88,
                            Pointer, data_10485eec, data_104868ec, data_10332b78,
                            Pointer, data_10485ee8, data_10486a8c, data_10332b68);

extern "C" bool fn_038d4864(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
