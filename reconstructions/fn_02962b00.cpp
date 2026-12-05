#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048e16c, data_1048e168, data_1016e7a8,
                            Pointer, data_1048c4fc, data_1048c500, data_1016e798,
                            Pointer, data_10485ed8, data_10486e88, data_1016e788,
                            Pointer, data_10485ed0, data_10486d38, data_1016e778);

extern "C" bool fn_02962b00(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
