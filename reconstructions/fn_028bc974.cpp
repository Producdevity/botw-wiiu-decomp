#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048db18, data_1048db1c, data_101568b8,
                            Pointer, data_1048dae0, data_1048dae4, data_101568a8,
                            Pointer, data_10485ed8, data_10486e88, data_10156898,
                            Pointer, data_10485ed0, data_10486d38, data_10156888);

extern "C" bool fn_028bc974(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
