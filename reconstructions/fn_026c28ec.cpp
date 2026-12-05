#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048c604, data_1048c608, data_10110d44,
                            Pointer, data_1048c5fc, data_1048c600, data_10110cec,
                            Pointer, data_10485ed8, data_10486e88, data_10110cdc,
                            Pointer, data_10485ed0, data_10486d38, data_10110ccc);

extern "C" bool fn_026c28ec(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
