#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048fcd0, data_1049061c, data_101bbaf0,
                            Pointer, data_1048fbdc, data_10490534, data_101bbae0,
                            Pointer, data_10485ed4, data_10486d3c, data_101bbad0,
                            Pointer, data_10485ed0, data_10486d38, data_101bbac0);

extern "C" bool fn_02beae24(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
