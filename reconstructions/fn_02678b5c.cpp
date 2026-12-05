#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048c360, data_1048c35c, data_101068e0,
                            Pointer, data_1048c358, data_1048c354, data_101068d0,
                            Pointer, data_10485ed8, data_10486e88, data_101068c0,
                            Pointer, data_10485ed0, data_10486d38, data_101068b0);

extern "C" bool fn_02678b5c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
