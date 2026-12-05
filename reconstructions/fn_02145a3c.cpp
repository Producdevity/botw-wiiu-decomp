#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10487cb4, data_10487cb0, data_1002c474,
                            Pointer, data_10487cac, data_10487ca8, data_1002c43c,
                            Pointer, data_10485ed4, data_10486d3c, data_1002c42c,
                            Pointer, data_10485ed0, data_10486d38, data_1002c41c);

extern "C" bool fn_02145a3c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
