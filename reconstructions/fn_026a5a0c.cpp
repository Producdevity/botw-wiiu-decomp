#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048c470, data_1048c46c, data_1010d138,
                            Pointer, data_1048b6fc, data_1048b700, data_1010d100,
                            Pointer, data_10485ed8, data_10486e88, data_1010d0f0,
                            Pointer, data_10485ed0, data_10486d38, data_1010d0e0);

extern "C" bool fn_026a5a0c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
