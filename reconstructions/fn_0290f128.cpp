#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048dd54, data_1048dd58, data_101620c8,
                            Pointer, data_1048dd40, data_1048dd3c, data_101620b8,
                            Pointer, data_10485ed8, data_10486e88, data_101620a8,
                            Pointer, data_10485ed0, data_10486d38, data_10162098);

extern "C" bool fn_0290f128(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
