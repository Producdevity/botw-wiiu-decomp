#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048df64, data_1048df68, data_10168a5c,
                            Pointer, data_1048cf68, data_1048cf64, data_10168a4c,
                            Pointer, data_1048cf60, data_1048cf5c, data_10168a3c,
                            Token, data_10485ed8, data_10486e88, data_10168a2c,
                            Token, data_10485ed0, data_10486d38, data_10168a1c);

extern "C" bool fn_0292dab4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
