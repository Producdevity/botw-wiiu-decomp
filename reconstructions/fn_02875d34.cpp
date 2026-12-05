#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048d7e0, data_1048d7e4, data_1014b394,
                            Pointer, data_1048c1b0, data_1048c1b4, data_1014b374,
                            Pointer, data_10485ed8, data_10486e88, data_1014b364,
                            Pointer, data_10485ed0, data_10486d38, data_1014b354);

extern "C" bool fn_02875d34(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
