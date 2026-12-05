#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048ddec, data_1048ddf0, data_101641c8,
                            Pointer, data_1048dd74, data_1048dd78, data_101641b8,
                            Pointer, data_10485ed8, data_10486e88, data_101641a8,
                            Pointer, data_10485ed0, data_10486d38, data_10164198);

extern "C" bool fn_02917b4c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
