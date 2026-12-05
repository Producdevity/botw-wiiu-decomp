#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048982c, data_10489830, data_10075648,
                            Pointer, data_10489824, data_10489828, data_10075638,
                            Pointer, data_10485ed4, data_10486d3c, data_10075628,
                            Pointer, data_10485ed0, data_10486d38, data_10075618);

extern "C" bool fn_022c5970(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
