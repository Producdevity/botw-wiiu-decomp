#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048fce0, data_10490630, data_101bceb4,
                            Pointer, data_1048fbdc, data_10490534, data_101bcea4,
                            Pointer, data_10485ed4, data_10486d3c, data_101bce94,
                            Pointer, data_10485ed0, data_10486d38, data_101bce84);

extern "C" bool fn_02bf99fc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
