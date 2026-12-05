#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048deec, data_1048def0, data_101672c0,
                            Pointer, data_1048cf60, data_1048cf5c, data_101672b0,
                            Pointer, data_10485ed8, data_10486e88, data_101672a0,
                            Pointer, data_10485ed0, data_10486d38, data_10167290);

extern "C" bool fn_02926424(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
