#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048cf2c, data_1048cf28, data_10133f6c,
                            Pointer, data_1048cf24, data_1048cf20, data_10133f5c,
                            Pointer, data_10485ed8, data_10486e88, data_10133f4c,
                            Pointer, data_10485ed0, data_10486d38, data_10133f3c);

extern "C" bool fn_027d9110(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
