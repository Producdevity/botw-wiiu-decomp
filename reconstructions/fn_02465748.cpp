#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048b008, data_1048b00c, data_100bcbb8,
                            Pointer, data_1048b000, data_1048b004, data_100bcba8,
                            Pointer, data_10485ed4, data_10486d3c, data_100bcb98,
                            Pointer, data_10485ed0, data_10486d38, data_100bcb88);

extern "C" bool fn_02465748(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
