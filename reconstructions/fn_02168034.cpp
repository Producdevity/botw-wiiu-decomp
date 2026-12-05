#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10487f80, data_10487f7c, data_10033788,
                            Pointer, data_10487130, data_10487158, data_10033750,
                            Pointer, data_10485ed4, data_10486d3c, data_10033740,
                            Pointer, data_10485ed0, data_10486d38, data_10033730);

extern "C" bool fn_02168034(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
