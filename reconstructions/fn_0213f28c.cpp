#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10487c40, data_10487c44, data_1002b3cc,
                            Pointer, data_10487c38, data_10487c3c, data_1002b3bc,
                            Pointer, data_10485ed4, data_10486d3c, data_1002b3ac,
                            Pointer, data_10485ed0, data_10486d38, data_1002b39c);

extern "C" bool fn_0213f28c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
