#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048de24, data_1048de28, data_1016466c,
                            Pointer, data_1048de1c, data_1048de20, data_1016465c,
                            Pointer, data_10485ed8, data_10486e88, data_1016464c,
                            Pointer, data_10485ed0, data_10486d38, data_1016463c);

extern "C" bool fn_02918780(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
