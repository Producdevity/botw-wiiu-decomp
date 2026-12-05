#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048b3f0, data_1048b3f4, data_100cd260,
                            Pointer, data_1048b288, data_1048b284, data_100cd250,
                            Pointer, data_10485ed8, data_10486e88, data_100cd240,
                            Pointer, data_10485ed0, data_10486d38, data_100cd230);

extern "C" bool fn_024ea140(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
