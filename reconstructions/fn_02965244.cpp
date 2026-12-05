#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048e1a8, data_1048e1ac, data_1016f168,
                            Pointer, data_1048e1a0, data_1048e1a4, data_1016f158,
                            Pointer, data_10485ed8, data_10486e88, data_1016f148,
                            Pointer, data_10485ed0, data_10486d38, data_1016f138);

extern "C" bool fn_02965244(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
