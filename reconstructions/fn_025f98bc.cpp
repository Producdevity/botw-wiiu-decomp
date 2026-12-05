#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048be78, data_1048be74, data_100f32d8,
                            Pointer, data_1048b4e0, data_1048b4e4, data_100f32c8,
                            Pointer, data_10485ed8, data_10486e88, data_100f32b8,
                            Pointer, data_10485ed0, data_10486d38, data_100f32a8);

extern "C" bool fn_025f98bc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
