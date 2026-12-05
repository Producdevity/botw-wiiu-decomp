#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048cf04, data_1048cf00, data_10133358,
                            Pointer, data_1048ceb4, data_1048ceb0, data_10133318,
                            Pointer, data_10485ed8, data_10486e88, data_10133308,
                            Pointer, data_10485ed0, data_10486d38, data_101332f8);

extern "C" bool fn_027d6464(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
