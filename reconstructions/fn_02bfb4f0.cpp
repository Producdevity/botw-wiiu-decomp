#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10490164, data_1049063c, data_101bd508,
                            Pointer, data_10490160, data_10490638, data_101bd4f8,
                            Pointer, data_10485ed8, data_10486e88, data_101bd480,
                            Pointer, data_10485ed0, data_10486d38, data_101bd470);

extern "C" bool fn_02bfb4f0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
