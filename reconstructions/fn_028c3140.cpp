#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048db48, data_1048db4c, data_10157964,
                            Pointer, data_1048c8d4, data_1048c8d8, data_10157954,
                            Pointer, data_10485ed8, data_10486e88, data_10157944,
                            Pointer, data_10485ed0, data_10486d38, data_10157934);

extern "C" bool fn_028c3140(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
