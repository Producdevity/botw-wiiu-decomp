#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048c534, data_1048c538, data_1010cd40,
                            Pointer, data_1048c33c, data_1048c340, data_1010cd30,
                            Pointer, data_10485ed8, data_10486e88, data_1010cd20,
                            Pointer, data_10485ed0, data_10486d38, data_1010cd10);

extern "C" bool fn_026a40ac(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
