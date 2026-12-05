#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10488804, data_10488808, data_1004bfc4,
                            Pointer, data_10487e58, data_10487e5c, data_1004bfb4,
                            Pointer, data_10485ed4, data_10486d3c, data_1004bfa4,
                            Pointer, data_10485ed0, data_10486d38, data_1004bf94);

extern "C" bool fn_021e74cc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
