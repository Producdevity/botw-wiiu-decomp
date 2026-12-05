#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048c820, data_1048c81c, data_101190e0,
                            Pointer, data_1048c710, data_1048c714, data_101190d0,
                            Pointer, data_10485ed8, data_10486e88, data_101190c0,
                            Pointer, data_10485ed0, data_10486d38, data_101190b0);

extern "C" bool fn_026f2e3c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
