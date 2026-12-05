#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048dfb0, data_1048dfb4, data_101697d8,
                            Pointer, data_1048cf60, data_1048cf5c, data_101697c8,
                            Pointer, data_10485ed8, data_10486e88, data_101697b8,
                            Pointer, data_10485ed0, data_10486d38, data_101697a8);

extern "C" bool fn_029325e4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
