#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048fcb4, data_10490614, data_101bb478,
                            Pointer, data_1048fbdc, data_10490534, data_101bb468,
                            Pointer, data_10485ed4, data_10486d3c, data_101bb448,
                            Pointer, data_10485ed0, data_10486d38, data_101bb438);

extern "C" bool fn_02be4274(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
