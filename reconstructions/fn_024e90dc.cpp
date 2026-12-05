#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048b3e8, data_1048b3ec, data_100cd068,
                            Pointer, data_1048b3d8, data_1048b3dc, data_100cd058,
                            Pointer, data_10485ed8, data_10486e88, data_100cd048,
                            Pointer, data_10485ed0, data_10486d38, data_100cd038);

extern "C" bool fn_024e90dc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
