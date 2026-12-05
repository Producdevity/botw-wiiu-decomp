#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048df38, data_1048df34, data_101680b4,
                            Pointer, data_1048cf60, data_1048cf5c, data_101680a4,
                            Pointer, data_10485ed8, data_10486e88, data_10168094,
                            Pointer, data_10485ed0, data_10486d38, data_10168084);

extern "C" bool fn_0292a4bc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
