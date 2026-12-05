#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048d900, data_1048d904, data_1014f084,
                            Pointer, data_1048b1b4, data_1048b1b8, data_1014f074,
                            Pointer, data_10485ed8, data_10486e88, data_1014f064,
                            Pointer, data_10485ed0, data_10486d38, data_1014f054);

extern "C" bool fn_0288ef4c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
