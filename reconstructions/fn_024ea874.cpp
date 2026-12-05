#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048b400, data_1048b404, data_100cd594,
                            Pointer, data_1048b1b4, data_1048b1b8, data_100cd584,
                            Pointer, data_10485ed8, data_10486e88, data_100cd574,
                            Pointer, data_10485ed0, data_10486d38, data_100cd564);

extern "C" bool fn_024ea874(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
