#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048b500, data_1048b504, data_100d1480,
                            Pointer, data_1048b4f8, data_1048b4fc, data_100d1450,
                            Pointer, data_10485ed8, data_10486e88, data_100d1440,
                            Pointer, data_10485ed0, data_10486d38, data_100d1430);

extern "C" bool fn_02501c1c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
