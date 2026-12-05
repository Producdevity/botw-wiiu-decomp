#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048d960, data_1048d964, data_10150118,
                            Pointer, data_1048d958, data_1048d95c, data_10150108,
                            Pointer, data_10485ed8, data_10486e88, data_101500f8,
                            Pointer, data_10485ed0, data_10486d38, data_101500e8);

extern "C" bool fn_02893278(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
