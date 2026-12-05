#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048df4c, data_1048df50, data_101686f0,
                            Pointer, data_1048cf60, data_1048cf5c, data_101686e0,
                            Pointer, data_10485ed8, data_10486e88, data_101686d0,
                            Pointer, data_10485ed0, data_10486d38, data_101686c0);

extern "C" bool fn_0292c648(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
