#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10487e48, data_10487e4c, data_10030614,
                            Pointer, data_10487e38, data_10487e3c, data_10030604,
                            Pointer, data_10485ed4, data_10486d3c, data_100305f4,
                            Pointer, data_10485ed0, data_10486d38, data_100305e4);

extern "C" bool fn_02158c74(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
