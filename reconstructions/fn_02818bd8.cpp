#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048d338, data_1048d33c, data_1013d670,
                            Pointer, data_1048d334, data_1048d330, data_1013d660,
                            Pointer, data_10485ed8, data_10486e88, data_1013d650,
                            Pointer, data_10485ed0, data_10486d38, data_1013d640);

extern "C" bool fn_02818bd8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
