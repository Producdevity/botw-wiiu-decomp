#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048c62c, data_1048c630, data_101118b8,
                            Pointer, data_1048b490, data_1048b494, data_101118a8,
                            Pointer, data_10485ed8, data_10486e88, data_10111898,
                            Pointer, data_10485ed0, data_10486d38, data_10111888);

extern "C" bool fn_026c60d4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
