#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048c728, data_1048c72c, data_10114a54,
                            Pointer, data_1048c074, data_1048c078, data_10114a44,
                            Pointer, data_10485ed8, data_10486e88, data_10114a34,
                            Pointer, data_10485ed0, data_10486d38, data_10114a24);

extern "C" bool fn_026d81d4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
