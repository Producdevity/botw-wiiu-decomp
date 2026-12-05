#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048c280, data_1048c284, data_10102ae0,
                            Pointer, data_1048c278, data_1048c27c, data_10102ac0,
                            Pointer, data_10485ed8, data_10486e88, data_10102ab0,
                            Pointer, data_10485ed0, data_10486d38, data_10102aa0);

extern "C" bool fn_0265dc90(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
