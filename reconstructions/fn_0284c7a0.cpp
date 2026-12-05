#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048d630, data_1048d634, data_10145208,
                            Pointer, data_1048d628, data_1048d62c, data_101451f8,
                            Pointer, data_10485ed8, data_10486e88, data_101451e8,
                            Pointer, data_10485ed0, data_10486d38, data_101451d8);

extern "C" bool fn_0284c7a0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
