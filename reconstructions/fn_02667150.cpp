#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048c2c4, data_1048c2c8, data_101040ec,
                            Pointer, data_1048c2bc, data_1048c2c0, data_101040ac,
                            Pointer, data_10485ed8, data_10486e88, data_1010409c,
                            Pointer, data_10485ed0, data_10486d38, data_1010408c);

extern "C" bool fn_02667150(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
