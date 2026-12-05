#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048ddac, data_1048ddb0, data_101636b8,
                            Pointer, data_1048dd74, data_1048dd78, data_101636a8,
                            Pointer, data_10485ed8, data_10486e88, data_10163698,
                            Pointer, data_10485ed0, data_10486d38, data_10163688);

extern "C" bool fn_02915424(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
