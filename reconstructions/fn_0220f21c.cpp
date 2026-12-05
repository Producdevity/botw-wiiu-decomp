#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10488bd0, data_10488bd4, data_10054e18,
                            Pointer, data_10488a34, data_10488a38, data_10054e08,
                            Pointer, data_10485ed4, data_10486d3c, data_10054df8,
                            Pointer, data_10485ed0, data_10486d38, data_10054de8);

extern "C" bool fn_0220f21c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
