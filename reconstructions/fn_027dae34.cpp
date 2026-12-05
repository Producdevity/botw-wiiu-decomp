#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048cf30, data_1048cf34, data_10134318,
                            Pointer, data_1048b260, data_1048b25c, data_101342f8,
                            Pointer, data_10485ed8, data_10486e88, data_101342e8,
                            Pointer, data_10485ed0, data_10486d38, data_101342c8);

extern "C" bool fn_027dae34(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
