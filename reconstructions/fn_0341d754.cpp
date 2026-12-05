#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10492650, data_10493c10, data_102c112c,
                            Pointer, data_10485f08, data_1048b0d8, data_102c111c,
                            Pointer, data_10485eec, data_104868ec, data_102c10dc,
                            Pointer, data_10485ee8, data_10486a8c, data_102c0e84);

extern "C" bool fn_0341d754(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
