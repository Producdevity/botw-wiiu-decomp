#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048ded8, data_1048ded4, data_10166d88,
                            Pointer, data_1048cf60, data_1048cf5c, data_10166d78,
                            Pointer, data_10485ed8, data_10486e88, data_10166d68,
                            Pointer, data_10485ed0, data_10486d38, data_10166d58);

extern "C" bool fn_02924c24(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
