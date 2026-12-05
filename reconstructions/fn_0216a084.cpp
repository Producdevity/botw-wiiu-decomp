#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10487f94, data_10487f98, data_10033e08,
                            Pointer, data_10487f8c, data_10487f90, data_10033df8,
                            Pointer, data_10485ed4, data_10486d3c, data_10033de8,
                            Pointer, data_10485ed0, data_10486d38, data_10033dd8);

extern "C" bool fn_0216a084(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
