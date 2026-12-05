#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048c37c, data_1048c378, data_10106e50,
                            Pointer, data_1048c33c, data_1048c340, data_10106e40,
                            Pointer, data_10485ed8, data_10486e88, data_10106e30,
                            Pointer, data_10485ed0, data_10486d38, data_10106e20);

extern "C" bool fn_0267a1f4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
