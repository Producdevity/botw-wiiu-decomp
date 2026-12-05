#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_104881bc, data_104881b8, data_10039888,
                            Pointer, data_104881b4, data_104881b0, data_10039878,
                            Pointer, data_10485ed4, data_10486d3c, data_10039868,
                            Pointer, data_10485ed0, data_10486d38, data_10039858);

extern "C" bool fn_02188ea8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
