#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048d920, data_1048d924, data_1014f3f4,
                            Pointer, data_1048d918, data_1048d91c, data_1014f3e4,
                            Pointer, data_10485ed8, data_10486e88, data_1014f3d4,
                            Pointer, data_10485ed0, data_10486d38, data_1014f3c4);

extern "C" bool fn_02890100(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
