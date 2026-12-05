#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048dd8c, data_1048dd90, data_10163080,
                            Pointer, data_1048dd74, data_1048dd78, data_10163070,
                            Pointer, data_10485ed8, data_10486e88, data_10163060,
                            Pointer, data_10485ed0, data_10486d38, data_10163050);

extern "C" bool fn_02914304(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
