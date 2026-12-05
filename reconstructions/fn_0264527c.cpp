#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048c160, data_1048c164, data_100fe7d4,
                            Pointer, data_1048b1d4, data_1048b1d8, data_100fe774,
                            Pointer, data_10485ed8, data_10486e88, data_100fe764,
                            Pointer, data_10485ed0, data_10486d38, data_100fe754);

extern "C" bool fn_0264527c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
