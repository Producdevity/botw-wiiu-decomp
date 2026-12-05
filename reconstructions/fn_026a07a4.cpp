#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048c504, data_1048c508, data_1010c4d0,
                            Pointer, data_1048c4fc, data_1048c500, data_1010c4c0,
                            Pointer, data_10485ed8, data_10486e88, data_1010c4b0,
                            Pointer, data_10485ed0, data_10486d38, data_1010c4a0);

extern "C" bool fn_026a07a4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
