#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048c388, data_1048c38c, data_10107078,
                            Pointer, data_1048c33c, data_1048c340, data_10107068,
                            Pointer, data_10485ed8, data_10486e88, data_10107058,
                            Pointer, data_10485ed0, data_10486d38, data_10107048);

extern "C" bool fn_0267aaac(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
