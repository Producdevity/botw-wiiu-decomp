#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048869c, data_104886a0, data_100478b8,
                            Pointer, data_10488680, data_1048867c, data_100478a8,
                            Pointer, data_10485ed4, data_10486d3c, data_10047898,
                            Pointer, data_10485ed0, data_10486d38, data_10047888);

extern "C" bool fn_021d72f8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
