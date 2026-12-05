#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048dc30, data_1048dc34, data_1015d378,
                            Pointer, data_1048b1d4, data_1048b1d8, data_1015d368,
                            Pointer, data_10485ed8, data_10486e88, data_1015d358,
                            Pointer, data_10485ed0, data_10486d38, data_1015d348);

extern "C" bool fn_028f01b0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
