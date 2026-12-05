#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048baa8, data_1048baac, data_100e4000,
                            Pointer, data_1048b8dc, data_1048b8d8, data_100e3eb0,
                            Pointer, data_10485ed8, data_10486e88, data_100e3ea0,
                            Pointer, data_10485ed0, data_10486d38, data_100e3e90);

extern "C" bool fn_0257e9ac(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
