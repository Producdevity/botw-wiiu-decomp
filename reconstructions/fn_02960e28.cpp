#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048e160, data_1048e164, data_1016e5e0,
                            Pointer, data_1048e050, data_1048e054, data_1016e5d0,
                            Pointer, data_1048c4fc, data_1048c500, data_1016e5c0,
                            Token, data_10485ed8, data_10486e88, data_1016e5b0,
                            Token, data_10485ed0, data_10486d38, data_1016e5a0);

extern "C" bool fn_02960e28(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
