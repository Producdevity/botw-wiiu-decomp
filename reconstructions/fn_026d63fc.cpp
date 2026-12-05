#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048c708, data_1048c70c, data_101143c0,
                            Pointer, data_1048c700, data_1048c704, data_101143b0,
                            Pointer, data_10485ed8, data_10486e88, data_101143a0,
                            Pointer, data_10485ed0, data_10486d38, data_10114390);

extern "C" bool fn_026d63fc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
