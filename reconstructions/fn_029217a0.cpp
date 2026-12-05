#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048de94, data_1048de98, data_101661f8,
                            Pointer, data_1048cf60, data_1048cf5c, data_101661e8,
                            Pointer, data_10485ed8, data_10486e88, data_101661d8,
                            Pointer, data_10485ed0, data_10486d38, data_101661c8);

extern "C" bool fn_029217a0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
