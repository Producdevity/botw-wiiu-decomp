#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048c7d4, data_1048c7d8, data_10117620,
                            Pointer, data_1048bb18, data_1048bb1c, data_101175d8,
                            Pointer, data_10485ed8, data_10486e88, data_101175c8,
                            Pointer, data_10485ed0, data_10486d38, data_10117550);

extern "C" bool fn_026e8f64(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
