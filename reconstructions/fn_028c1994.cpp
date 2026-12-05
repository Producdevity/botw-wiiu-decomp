#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048db3c, data_1048db38, data_101574e4,
                            Pointer, data_1048b1d4, data_1048b1d8, data_101574d4,
                            Pointer, data_10485ed8, data_10486e88, data_101574c4,
                            Pointer, data_10485ed0, data_10486d38, data_101574b4);

extern "C" bool fn_028c1994(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
