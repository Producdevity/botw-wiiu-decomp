#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048b608, data_1048b60c, data_10161eac,
                            Pointer, data_104892c8, data_1048b1fc, data_10161e8c,
                            Pointer, data_10485ed8, data_10486e88, data_10161e7c,
                            Pointer, data_10485ed0, data_10486d38, data_10161e6c);

extern "C" bool fn_0290e79c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
