#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048d848, data_1048d84c, data_1014d118,
                            Pointer, data_1048bd44, data_1048bd48, data_1014d108,
                            Pointer, data_10485ed8, data_10486e88, data_1014d0f8,
                            Pointer, data_10485ed0, data_10486d38, data_1014d0e8);

extern "C" bool fn_02883d84(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
