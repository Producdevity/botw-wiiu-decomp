#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048d358, data_1048d35c, data_1013de24,
                            Pointer, data_1048d350, data_1048d354, data_1013de14,
                            Pointer, data_10485ed8, data_10486e88, data_1013de04,
                            Pointer, data_10485ed0, data_10486d38, data_1013ddf4);

extern "C" bool fn_0281b564(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
