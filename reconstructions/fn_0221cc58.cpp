#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10488d84, data_10488d88, data_1005894c,
                            Pointer, data_10488978, data_1048897c, data_1005893c,
                            Pointer, data_10485ed4, data_10486d3c, data_1005892c,
                            Pointer, data_10485ed0, data_10486d38, data_1005891c);

extern "C" bool fn_0221cc58(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
