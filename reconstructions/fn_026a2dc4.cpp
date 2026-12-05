#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048c51c, data_1048c520, data_1010c9bc,
                            Pointer, data_1048c33c, data_1048c340, data_1010c96c,
                            Pointer, data_10485ed8, data_10486e88, data_1010c95c,
                            Pointer, data_10485ed0, data_10486d38, data_1010c94c);

extern "C" bool fn_026a2dc4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
