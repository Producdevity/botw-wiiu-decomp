#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048cf38, data_1048cf3c, data_10134504,
                            Pointer, data_1048b1d4, data_1048b1d8, data_101344e4,
                            Pointer, data_10485ed8, data_10486e88, data_101344d4,
                            Pointer, data_10485ed0, data_10486d38, data_101344c4);

extern "C" bool fn_027db394(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
