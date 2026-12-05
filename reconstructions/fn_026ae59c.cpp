#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048c57c, data_1048c580, data_1010e730,
                            Pointer, data_1048b490, data_1048b494, data_1010e710,
                            Pointer, data_10485ed8, data_10486e88, data_1010e700,
                            Pointer, data_10485ed0, data_10486d38, data_1010e6f0);

extern "C" bool fn_026ae59c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
