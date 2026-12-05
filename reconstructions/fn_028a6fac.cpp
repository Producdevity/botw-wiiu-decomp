#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048c64c, data_1048c650, data_10154154,
                            Pointer, data_1048b5e0, data_1048b5e4, data_10154134,
                            Pointer, data_10485ed8, data_10486e88, data_10154124,
                            Pointer, data_10485ed0, data_10486d38, data_10154114);

extern "C" bool fn_028a6fac(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
