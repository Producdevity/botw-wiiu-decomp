#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048b540, data_1048b544, data_100d2130,
                            Pointer, data_1048b53c, data_1048b538, data_100d2120,
                            Pointer, data_10485ed8, data_10486e88, data_100d2110,
                            Pointer, data_10485ed0, data_10486d38, data_100d2100);

extern "C" bool fn_025070b8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
