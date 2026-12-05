#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048c344, data_1048c348, data_10106584,
                            Pointer, data_1048c33c, data_1048c340, data_10106574,
                            Pointer, data_10485ed8, data_10486e88, data_10106564,
                            Pointer, data_10485ed0, data_10486d38, data_10106554);

extern "C" bool fn_02675724(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
