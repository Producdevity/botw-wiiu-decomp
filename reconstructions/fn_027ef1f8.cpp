#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048d0b8, data_1048d0bc, data_101387d8,
                            Pointer, data_1048bb18, data_1048bb1c, data_101387c8,
                            Pointer, data_10485ed8, data_10486e88, data_101387b8,
                            Pointer, data_10485ed0, data_10486d38, data_101387a8);

extern "C" bool fn_027ef1f8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
