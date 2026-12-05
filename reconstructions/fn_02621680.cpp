#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048c01c, data_1048c020, data_100f9020,
                            Pointer, data_1048b490, data_1048b494, data_100f9000,
                            Pointer, data_10485ed8, data_10486e88, data_100f8ff0,
                            Pointer, data_10485ed0, data_10486d38, data_100f8fe0);

extern "C" bool fn_02621680(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
