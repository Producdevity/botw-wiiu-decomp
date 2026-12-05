#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048d754, data_1048d750, data_1014848c,
                            Pointer, data_10486e8c, data_10486e90, data_10148414,
                            Pointer, data_10485ed8, data_10486e88, data_10148404,
                            Pointer, data_10485ed0, data_10486d38, data_101483f4);

extern "C" bool fn_028615c4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
