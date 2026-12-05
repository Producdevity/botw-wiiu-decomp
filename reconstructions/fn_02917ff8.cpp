#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048de14, data_1048de18, data_101644f8,
                            Pointer, data_1048cf60, data_1048cf5c, data_101644e8,
                            Pointer, data_10485ed8, data_10486e88, data_101644d8,
                            Pointer, data_10485ed0, data_10486d38, data_101644c8);

extern "C" bool fn_02917ff8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
