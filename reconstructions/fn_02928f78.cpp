#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048df1c, data_1048df20, data_10167bd8,
                            Pointer, data_1048cf60, data_1048cf5c, data_10167bc8,
                            Pointer, data_10485ed8, data_10486e88, data_10167bb8,
                            Pointer, data_10485ed0, data_10486d38, data_10167ba8);

extern "C" bool fn_02928f78(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
