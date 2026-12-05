#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048bf1c, data_1048bf20, data_100f5714,
                            Pointer, data_1048bf18, data_1048bf14, data_100f5704,
                            Pointer, data_10485ed8, data_10486e88, data_100f56f4,
                            Pointer, data_10485ed0, data_10486d38, data_100f56e4);

extern "C" bool fn_026079a4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
