#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048c5b0, data_1048c5b4, data_1010f3bc,
                            Pointer, data_1048b780, data_1048b784, data_1010f3ac,
                            Pointer, data_10485ed8, data_10486e88, data_1010f39c,
                            Pointer, data_10485ed0, data_10486d38, data_1010f38c);

extern "C" bool fn_026b30d0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
