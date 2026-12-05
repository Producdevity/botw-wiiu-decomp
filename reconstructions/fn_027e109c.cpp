#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048cf68, data_1048cf64, data_101351a0,
                            Pointer, data_1048cf60, data_1048cf5c, data_10135190,
                            Pointer, data_10485ed8, data_10486e88, data_10135180,
                            Pointer, data_10485ed0, data_10486d38, data_10135170);

extern "C" bool fn_027e109c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
