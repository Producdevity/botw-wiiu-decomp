#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048decc, data_1048ded0, data_10166c1c,
                            Pointer, data_1048cf60, data_1048cf5c, data_10166c0c,
                            Pointer, data_10485ed8, data_10486e88, data_10166bfc,
                            Pointer, data_10485ed0, data_10486d38, data_10166bec);

extern "C" bool fn_02924474(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
